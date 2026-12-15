// RUN: rm -rf %t && split-file %s %t
// RUN: %clang_cc1 -triple aarch64-unknown-linux-gnu -fptrauth-intrinsics \
// RUN:   -fsanitize=kcfi -emit-llvm -o /dev/null -verify %t/signed.c
// RUN: %clang_cc1 -triple aarch64-unknown-linux-gnu -fptrauth-intrinsics \
// RUN:   -fsanitize=kcfi -emit-llvm -o - %t/allowed.c \
// RUN:   | FileCheck %s --check-prefix=KCFI
// RUN: %if aarch64-registered-target %{ \
// RUN:   %clang_cc1 -triple aarch64-unknown-linux-gnu -target-feature +pauth \
// RUN:     -fptrauth-intrinsics -fsanitize=kcfi -emit-obj -o /dev/null \
// RUN:     %t/allowed.c \
// RUN: %}
// RUN: %clang_cc1 -triple aarch64-unknown-linux-gnu -fptrauth-intrinsics \
// RUN:   -fsanitize=ucfi-icall -emit-llvm -o - %t/signed.c \
// RUN:   | FileCheck %s --check-prefix=UCFI
// RUN: %if aarch64-registered-target %{ \
// RUN:   %clang --target=aarch64-linux-pauthtest -march=armv8.3-a \
// RUN:     -fno-ptrauth-calls -fsanitize=ucfi -O0 -c -o /dev/null %t/signed.c && \
// RUN:   %clang --target=aarch64-linux-pauthtest -march=armv8.3-a \
// RUN:     -fno-ptrauth-calls -fsanitize=ucfi -O2 -c -o /dev/null %t/signed.c \
// RUN: %}

//--- signed.c
typedef void (*fn_t)(void);

// UCFI-LABEL: define dso_local void @call_signed(
void call_signed(fn_t __ptrauth(0, 0, 0) *p) {
  // UCFI: call void %{{[^(]+}}() [ "ptrauth"(i32 0, i64 0) ]
  // expected-error@+1 {{'-fsanitize=kcfi' is not supported with pointer-authenticated indirect calls}}
  (*p)();
}

// UCFI-LABEL: define dso_local void @call_unsigned(
void call_unsigned(fn_t p) {
  // UCFI: call void %{{[^(]+}}() [ "kcfi"(i32 {{[0-9-]+}}) ]
  p();
}

//--- allowed.c
typedef void (*fn_t)(void);
typedef void (__attribute__((cfi_unchecked_callee)) *unchecked_fn_t)(void);

// KCFI-LABEL: define dso_local void @call_no_sanitize(
__attribute__((no_sanitize("kcfi")))
void call_no_sanitize(fn_t __ptrauth(0, 0, 0) *p) {
  // KCFI: call void %{{[^(]+}}() [ "ptrauth"(i32 0, i64 0) ]
  (*p)();
}

// KCFI-LABEL: define dso_local void @call_unchecked(
void call_unchecked(unchecked_fn_t __ptrauth(0, 0, 0) *p) {
  // KCFI: call void %{{[^(]+}}() [ "ptrauth"(i32 0, i64 0) ]
  (*p)();
}

// KCFI-LABEL: define dso_local void @call_via_unsigned(
void call_via_unsigned(fn_t __ptrauth(0, 0, 0) *p) {
  // KCFI: call i64 @llvm.ptrauth.auth(
  // KCFI: call void %{{[^(]+}}() [ "kcfi"(i32 {{[0-9-]+}}) ]
  fn_t f = *p;
  f();
}
