// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=cfi-mfcall -o - %s -fvisibility=hidden | FileCheck %s --check-prefixes=CHECK,CFI
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=kcfi -o - %s | FileCheck %s --check-prefixes=CHECK,KCFI

#define CFI_UNCHECKED_CALLEE __attribute__((cfi_unchecked_callee))

class A {};

// CHECK-LABEL: _Z14MemberFuncCallP1AMS_FvvE
void MemberFuncCall(A *s, void (A::*p)()) {
  // CHECK:      memptr.virtual:
  // CHECK-NEXT:   [[VTABLE:%.*]] = load ptr, ptr {{.*}}, align 8
  // CHECK-NEXT:   [[OFFSET:%.*]] = sub i64 %memptr.ptr, 1
  // CFI-NEXT:     [[FUNC:%.*]] = getelementptr i8, ptr [[VTABLE]], i64 [[OFFSET]]
  // CFI-NEXT:     [[VALID:%.*]] = call i1 @llvm.type.test(ptr [[FUNC]], metadata !"_ZTSM1AFvvE.virtual")
  // CHECK-NEXT:   [[FUNC:%.*]] = getelementptr i8, ptr [[VTABLE]], i64 [[OFFSET]]
  // CHECK-NEXT:   %memptr.virtualfn = load ptr, ptr [[FUNC]], align 8
  // CFI-NEXT:     {{.*}}= call i1 @llvm.type.test(ptr [[VTABLE]], metadata !"all-vtables")
  // CFI-NEXT:     br i1 [[VALID]], label %[[CONT:.*]], label %handler.cfi_check_fail{{.*}}

  // CFI:        [[CONT]]:
  // CHECK-NEXT:   br label %memptr.end

  // CHECK:      memptr.nonvirtual:
  // CHECK-NEXT:   %memptr.nonvirtualfn = inttoptr i64 %memptr.ptr to ptr
  // CFI-NEXT:     [[VALID:%.*]] = call i1 @llvm.type.test(ptr %memptr.nonvirtualfn, metadata !"_ZTSM1AFvvE")
  // CFI-NEXT:     [[VALID2:%.*]] = or i1 false, [[VALID]]
  // CFI-NEXT:     br i1 [[VALID2]], label %[[CONT2:.*]], label %handler.cfi_check_fail{{.*}}

  // CFI:        [[CONT2]]:
  // CHECK-NEXT:   br label %memptr.end

  // CHECK:      memptr.end:
  // CFI-NEXT:     [[CALLEE:%.*]] = phi ptr [ %memptr.virtualfn, %[[CONT]] ], [ %memptr.nonvirtualfn, %[[CONT2]] ]
  // KCFI-NEXT:    [[CALLEE:%.*]] = phi ptr [ %memptr.virtualfn, %memptr.virtual ], [ %memptr.nonvirtualfn, %memptr.nonvirtual ]
  // KCFI-NEXT:    call void [[CALLEE]](ptr noundef nonnull align 1 dereferenceable(1) %{{[^)]+}}) [ "kcfi"(i32 {{[^)]+}}) ]
  (s->*p)();
}

// CHECK-LABEL: _Z19MemberFuncCallNoCFIP1AMS_FvvE
// CFI-NOT: llvm.type.test
void MemberFuncCallNoCFI(A *s, void (CFI_UNCHECKED_CALLEE A::*p)()) {
  // CHECK:      memptr.virtual:
  // CHECK-NEXT:   [[VTABLE:%.*]] = load ptr, ptr {{.*}}, align 8
  // CHECK-NEXT:   [[OFFSET:%.*]] = sub i64 %memptr.ptr, 1
  // CHECK-NEXT:   [[FUNC:%.*]] = getelementptr i8, ptr [[VTABLE]], i64 [[OFFSET]]
  // CHECK-NEXT:   %memptr.virtualfn = load ptr, ptr [[FUNC]], align 8
  // CHECK-NEXT:   br label %memptr.end

  // CHECK:      memptr.nonvirtual:
  // CHECK-NEXT:   %memptr.nonvirtualfn = inttoptr i64 %memptr.ptr to ptr
  // CHECK-NEXT:   br label %memptr.end

  // CHECK:      memptr.end:
  // CHECK-NEXT:   [[CALLEE:%.*]] = phi ptr [ %memptr.virtualfn, %memptr.virtual ], [ %memptr.nonvirtualfn, %memptr.nonvirtual ]
  // KCFI-NEXT:    call void [[CALLEE]](ptr noundef nonnull align 1 dereferenceable(1) %{{[^)]+}})
  // KCFI-NOT:     [ "kcfi"
  (s->*p)();
}

struct CheckedBase {
  virtual void f() {}
};
struct UncheckedMid : CheckedBase {
  void f() override CFI_UNCHECKED_CALLEE {}
};
struct UncheckedDerived : UncheckedMid {
  void f() override CFI_UNCHECKED_CALLEE {}
};

struct UncheckedBase {
  virtual void g() CFI_UNCHECKED_CALLEE {}
};
struct UncheckedOnlyDerived : UncheckedBase {
  void g() override CFI_UNCHECKED_CALLEE {}
};

// CHECK-LABEL: _Z23UseVirtualOverridesTestv
void UseVirtualOverridesTest() {
  UncheckedDerived d;
  void (CheckedBase::*p)() = &CheckedBase::f;
  // KCFI: call void %{{[^(]+}}(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) [ "kcfi"(i32 [[#%d,BASE_HASH:]]) ]
  (static_cast<CheckedBase *>(&d)->*p)();
  UncheckedOnlyDerived u;
  (void)u;
}

// Virtual overrides of a checked base method retain !kcfi_type (including
// transitively), while overrides of an unchecked-only base method omit it.
// KCFI-DAG: define linkonce_odr void @_ZN11CheckedBase1fEv(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) unnamed_addr #[[#]] comdat align 2 !kcfi_type ![[#BASE_TYPE:]] {
// KCFI-DAG: define linkonce_odr void @_ZN12UncheckedMid1fEv(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) unnamed_addr #[[#]] comdat align 2 !kcfi_type ![[#BASE_TYPE]] {
// KCFI-DAG: define linkonce_odr void @_ZN16UncheckedDerived1fEv(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) unnamed_addr #[[#]] comdat align 2 !kcfi_type ![[#BASE_TYPE]] {
// KCFI-DAG: define linkonce_odr void @_ZN13UncheckedBase1gEv(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) unnamed_addr #[[#]] comdat align 2 {
// KCFI-DAG: define linkonce_odr void @_ZN20UncheckedOnlyDerived1gEv(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}}) unnamed_addr #[[#]] comdat align 2 {
// KCFI-DAG: ![[#BASE_TYPE]] = !{i32 [[#BASE_HASH]]}
