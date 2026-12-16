// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=ucfi-icall -fexceptions -fcxx-exceptions -o %t.cc1.ll %s
// RUN: FileCheck %s < %t.cc1.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t.cc1.ll
// RUN: %clang --target=x86_64-unknown-linux-gnu -S -emit-llvm -fsanitize=ucfi -fexceptions -fcxx-exceptions -o %t.drv.ll %s
// RUN: FileCheck %s < %t.drv.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t.drv.ll
// RUN: %if x86-registered-target %{ %clang --target=x86_64-unknown-linux-gnu -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}
// RUN: %if aarch64-registered-target %{ %clang --target=aarch64-unknown-linux-gnu -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}
// RUN: %if arm-registered-target %{ %clang --target=armv7-unknown-linux-gnueabihf -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}
// RUN: %if arm-registered-target %{ %clang --target=thumbv7-unknown-linux-gnueabihf -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}
// RUN: %if riscv-registered-target %{ %clang --target=riscv64-unknown-linux-gnu -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}
// RUN: %if hexagon-registered-target %{ %clang --target=hexagon-unknown-linux-musl -fsanitize=ucfi -fexceptions -fcxx-exceptions -c -o /dev/null %s %}

struct Base {
  virtual int virt(int x) { return x + 1; }
  virtual Base *clone() { return this; }
  int method(int x) { return x + 2; }
  int unchecked_method(int x) __attribute__((cfi_unchecked_callee)) {
    return x + 3;
  }
  virtual ~Base() = default;
};

struct Derived : Base {
  int virt(int x) override { return x * 2; }
  Derived *clone() override { return this; }
};

template <typename T>
T templated_fn(T x) { return x + 1; }

typedef int (*FnPtr)(int);
typedef int (*UncheckedFnPtr)(int) __attribute__((cfi_unchecked_callee));
typedef int (Base::*MemFnPtr)(int);
typedef Base *(Base::*CloneMemFnPtr)();
typedef int (__attribute__((cfi_unchecked_callee)) Base::*UncheckedMemFnPtr)(
    int);

// Virtual call via base pointer (not yet instrumented by ucfi-icall).
// CHECK-LABEL: define dso_local noundef i32 @_Z10call_vcallP4Basei(
int call_vcall(Base *b, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(ptr noundef nonnull align 8 dereferenceable(8) %{{[^,]+}}, i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return b->virt(x);
}

// Indirect call via member function pointer (not instrumented by ucfi-icall,
// matching cfi-icall, so valid covariant-return virtual overrides do not trap).
// CHECK-LABEL: define dso_local noundef i32 @_Z11call_memptrP4BaseMS_FiiEi(
int call_memptr(Base *b, MemFnPtr mfp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(ptr noundef nonnull align 8 dereferenceable(8) %{{[^,]+}}, i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return (b->*mfp)(x);
}

// Covariant-return virtual override called via member function pointer.
// CHECK-LABEL: define dso_local noundef ptr @_Z21call_covariant_memptrP4BaseMS_FS0_vE(
Base *call_covariant_memptr(Base *b, CloneMemFnPtr mfp) {
  // CHECK: call noundef ptr %{{[^(]+}}(ptr noundef nonnull align 8 dereferenceable(8) %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return (b->*mfp)();
}

// Unchecked member function pointer also has no uCFI check.
// CHECK-LABEL: define dso_local i32 @call_unchecked_memptr(
extern "C" int call_unchecked_memptr(Base *b, UncheckedMemFnPtr mfp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(ptr noundef nonnull align 8 dereferenceable(8) %{{[^,]+}}, i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return (b->*mfp)(x);
}

// Stateless lambda converted to a function pointer and called indirectly.
// CHECK-LABEL: define dso_local noundef i32 @_Z11call_lambdai(
int call_lambda(int x) {
  FnPtr fp = [](int v) -> int { return v + 42; };
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}}) [ "kcfi"(i32 [[#%d,FN_HASH:]]) ]
  return fp(x);
}

// Instantiated template called indirectly.
// CHECK-LABEL: define dso_local noundef i32 @_Z13call_templatei(
int call_template(int x) {
  FnPtr fp = &templated_fn<int>;
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}}) [ "kcfi"(i32 [[#FN_HASH]]) ]
  return fp(x);
}
// CHECK: define linkonce_odr{{.*}} noundef i32 @_Z12templated_fnIiET_S0_({{.*}} !kcfi_type ![[#FN_TYPE:]]

// Unchecked C++ function pointer.
// CHECK-LABEL: define dso_local i32 @call_unchecked(
extern "C" int call_unchecked(UncheckedFnPtr fp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return fp(x);
}

// Indirect invoke inside a try/catch block.
// CHECK-LABEL: define dso_local noundef i32 @_Z11call_invokePFiiEi(
int call_invoke(FnPtr fp, int x) {
  try {
    // CHECK: invoke noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}}) [ "kcfi"(i32 [[#FN_HASH]]) ]
    return fp(x);
  } catch (...) {
    return -1;
  }
}

// no_sanitize("ucfi") and no_sanitize("ucfi-icall") disable uCFI checks.
// CHECK-LABEL: define dso_local noundef i32 @_Z16no_sanitize_ucfiPFiiEi(
int __attribute__((no_sanitize("ucfi"))) no_sanitize_ucfi(FnPtr fp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return fp(x);
}

// CHECK-LABEL: define dso_local noundef i32 @_Z22no_sanitize_ucfi_icallPFiiEi(
int __attribute__((no_sanitize("ucfi-icall")))
no_sanitize_ucfi_icall(FnPtr fp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}})
  // CHECK-NOT: [ "kcfi"
  return fp(x);
}

// no_sanitize("kcfi") and no_sanitize("cfi") must not disable uCFI.
// CHECK-LABEL: define dso_local noundef i32 @_Z16no_sanitize_kcfiPFiiEi(
int __attribute__((no_sanitize("kcfi"))) no_sanitize_kcfi(FnPtr fp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}}) [ "kcfi"(i32 [[#FN_HASH]]) ]
  return fp(x);
}

// CHECK-LABEL: define dso_local noundef i32 @_Z15no_sanitize_cfiPFiiEi(
int __attribute__((no_sanitize("cfi"))) no_sanitize_cfi(FnPtr fp, int x) {
  // CHECK: call noundef i32 %{{[^(]+}}(i32 noundef %{{[^)]+}}) [ "kcfi"(i32 [[#FN_HASH]]) ]
  return fp(x);
}

// CHECK-LABEL: define dso_local noundef i32 @_Z5entryi(
int entry(int x) {
  Derived d;
  Base *c = call_covariant_memptr(&d, &Base::clone);
  return call_vcall(c, x) +
         call_memptr(&d, &Base::method, x) +
         call_unchecked_memptr(&d, &Base::unchecked_method, x) +
         call_lambda(x) +
         call_template(x) +
         call_invoke(&templated_fn<int>, x);
}

// CHECK-DAG: define linkonce_odr{{.*}} noundef i32 @_ZN4Base6methodEi({{.*}} !kcfi_type ![[#]]
// CHECK-DAG: define linkonce_odr{{.*}} noundef i32 @_ZN4Base16unchecked_methodEi(ptr noundef nonnull align 8 dereferenceable(8) %{{[^,]+}}, i32 noundef %{{[^)]+}}) #[[#]] comdat align 2 {
// CHECK-DAG: define linkonce_odr{{.*}} noundef i32 @_ZN4Base4virtEi({{.*}} !kcfi_type ![[#]]
// CHECK-DAG: define linkonce_odr{{.*}} noundef i32 @_ZN7Derived4virtEi({{.*}} !kcfi_type ![[#]]
// CHECK-DAG: define linkonce_odr{{.*}} noundef ptr @_ZN4Base5cloneEv({{.*}} !kcfi_type ![[#]]
// CHECK-DAG: define linkonce_odr{{.*}} noundef ptr @_ZN7Derived5cloneEv({{.*}} !kcfi_type ![[#]]
// CHECK-DAG: define internal noundef i32 @"_ZZ11call_lambdaiEN3$_08__invokeEi"({{.*}} !kcfi_type ![[#FN_TYPE]]
// CHECK-DAG: ![[#]] = !{i32 4, !"ucfi", i32 1}
// CHECK-DAG: ![[#FN_TYPE]] = !{i32 [[#FN_HASH]]}

// Separate pass because FileCheck does not apply --implicit-check-not inside or
// after a trailing CHECK-DAG block.
// NO-KCFI-FLAGS-NOT: !"kcfi"
// NO-KCFI-FLAGS-NOT: !"kcfi-arity"
