//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file contains the declaration of the MachineHashCFIPass class, which
/// is a machine pass that lowers hash-based control flow integrity checks
/// (shared by uCFI and kCFI).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_CODEGEN_HASHCFI_H
#define LLVM_CODEGEN_HASHCFI_H

#include "llvm/CodeGen/MachinePassManager.h"

namespace llvm {

class MachineHashCFIPass : public RequiredPassInfoMixin<MachineHashCFIPass> {
public:
  LLVM_ABI PreservedAnalyses run(MachineFunction &MF,
                                 MachineFunctionAnalysisManager &MFAM);
};

} // namespace llvm

#endif // LLVM_CODEGEN_HASHCFI_H
