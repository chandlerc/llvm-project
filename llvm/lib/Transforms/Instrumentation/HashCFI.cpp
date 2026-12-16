//===-- HashCFI.cpp - Generic hash-based CFI bundle lowering ----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This pass emits generic hash-based CFI indirect call checks (shared by uCFI
// and kCFI) for targets that don't support lowering "kcfi" operand bundles in
// the back-end.
//
//===----------------------------------------------------------------------===//

#include "llvm/Transforms/Instrumentation/HashCFI.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DiagnosticInfo.h"
#include "llvm/IR/DiagnosticPrinter.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/MDBuilder.h"
#include "llvm/IR/Module.h"
#include "llvm/TargetParser/Triple.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"

using namespace llvm;

#define DEBUG_TYPE "hash-cfi"

STATISTIC(NumHashCFIChecks, "Number of kcfi operands transformed into checks");

namespace {
class DiagnosticInfoHashCFI : public DiagnosticInfo {
  const Twine &Msg;

public:
  DiagnosticInfoHashCFI(const Twine &DiagMsg LLVM_LIFETIME_BOUND,
                        DiagnosticSeverity Severity = DS_Error)
      : DiagnosticInfo(DK_Linker, Severity), Msg(DiagMsg) {}
  void print(DiagnosticPrinter &DP) const override { DP << Msg; }
};
} // namespace

static void lowerTrapCheck(CallBase *CB, const Triple &T, IntegerType *Int32Ty,
                           MDNode *VeryUnlikelyWeights) {
  // Get the expected hash value.
  const uint32_t ExpectedHash =
      cast<ConstantInt>(CB->getOperandBundle(LLVMContext::OB_kcfi)->Inputs[0])
          ->getZExtValue();

  // Drop the KCFI operand bundle.
  CallBase *Call = CallBase::removeOperandBundle(CB, LLVMContext::OB_kcfi,
                                                 CB->getIterator());
  assert(Call != CB);
  Call->copyMetadata(*CB);
  CB->replaceAllUsesWith(Call);
  CB->eraseFromParent();

  if (!Call->isIndirectCall())
    return;

  // Emit a check and trap if the target hash doesn't match.
  IRBuilder<> Builder(Call);
  Value *FuncPtr = Call->getCalledOperand();
  // ARM uses the least significant bit of the function pointer to select
  // between ARM and Thumb modes for the callee. Instructions are always
  // at least 16-bit aligned, so clear the LSB before we compute the hash
  // location.
  if (T.isARM() || T.isThumb()) {
    FuncPtr = Builder.CreateIntToPtr(
        Builder.CreateAnd(Builder.CreatePtrToInt(FuncPtr, Int32Ty),
                          ConstantInt::getSigned(Int32Ty, -2)),
        FuncPtr->getType());
  }
  Value *HashPtr = Builder.CreateConstInBoundsGEP1_32(Int32Ty, FuncPtr, -1);
  Value *Test = Builder.CreateICmpNE(Builder.CreateLoad(Int32Ty, HashPtr),
                                     ConstantInt::get(Int32Ty, ExpectedHash));
  Instruction *ThenTerm =
      SplitBlockAndInsertIfThen(Test, Call, false, VeryUnlikelyWeights);
  Builder.SetInsertPoint(ThenTerm);
  Builder.CreateIntrinsic(Intrinsic::debugtrap, {});
  ++NumHashCFIChecks;
}

static bool lowerTrapBundles(Function &F) {
  // Find call and invoke instructions with KCFI operand bundles.
  SmallVector<CallBase *> TrapCalls;
  for (Instruction &I : instructions(F)) {
    if (auto *CB = dyn_cast<CallBase>(&I))
      if (CB->getOperandBundle(LLVMContext::OB_kcfi))
        TrapCalls.push_back(CB);
  }

  if (TrapCalls.empty())
    return false;

  Module &M = *F.getParent();
  LLVMContext &Ctx = M.getContext();
  // patchable-function-prefix emits nops between the KCFI type identifier
  // and the function start. As we don't know the size of the emitted nops,
  // don't allow this attribute with generic lowering.
  if (F.hasFnAttribute("patchable-function-prefix"))
    Ctx.diagnose(DiagnosticInfoHashCFI(
        (M.hasUCFI() && !M.hasKCFI())
            ? "-fpatchable-function-entry=N,M, where M>0 is not "
              "compatible with -fsanitize=ucfi on this target"
            : "-fpatchable-function-entry=N,M, where M>0 is not "
              "compatible with -fsanitize=kcfi on this target"));

  IntegerType *Int32Ty = Type::getInt32Ty(Ctx);
  MDNode *VeryUnlikelyWeights = MDBuilder(Ctx).createUnlikelyBranchWeights();
  Triple T(M.getTargetTriple());

  for (CallBase *CB : TrapCalls)
    lowerTrapCheck(CB, T, Int32Ty, VeryUnlikelyWeights);
  return true;
}

PreservedAnalyses HashCFIPass::run(Function &F, FunctionAnalysisManager &AM) {
  const Module *M = F.getParent();
  if (!M->hasKCFI() && !M->hasUCFI())
    return PreservedAnalyses::all();

  if (!lowerTrapBundles(F))
    return PreservedAnalyses::all();
  return PreservedAnalyses::none();
}
