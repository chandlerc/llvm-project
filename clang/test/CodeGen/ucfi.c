// RUN: rm -rf %t && split-file %s %t
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=ucfi-icall -o %t/cc1.ll %t/ucfi.c
// RUN: FileCheck %s --check-prefixes=CHECK < %t/cc1.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t/cc1.ll
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=ucfi-icall -fsanitize-kcfi-arity -o %t/arity.ll %t/ucfi.c
// RUN: FileCheck %s --check-prefixes=CHECK < %t/arity.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t/arity.ll
// RUN: %clang --target=x86_64-unknown-linux-gnu -S -emit-llvm -fsanitize=ucfi -o %t/drv.ll %t/ucfi.c
// RUN: FileCheck %s --check-prefixes=CHECK < %t/drv.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t/drv.ll
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -fsanitize=ucfi-icall -fpatchable-function-entry-offset=3 -o %t/offset.ll %t/ucfi.c
// RUN: FileCheck %s --check-prefixes=CHECK,OFFSET < %t/offset.ll
// RUN: FileCheck %s --check-prefix=NO-KCFI-FLAGS < %t/offset.ll
// RUN: %clang --target=x86_64-unknown-linux-gnu -S -emit-llvm -fsanitize=ucfi -fsanitize-ignorelist=%t/ignorelist.txt -o - %t/ucfi.c | FileCheck %s --check-prefixes=IGNORELIST
// RUN: %clang --target=x86_64-unknown-linux-gnu -S -emit-llvm -fsanitize=kcfi -fsanitize-ignorelist=%t/ignorelist.txt -o - %t/ignorelist_other.c | FileCheck %s --check-prefix=IGNORELIST-KCFI
// RUN: %clang --target=x86_64-unknown-linux-gnu -S -emit-llvm -flto -fvisibility=hidden -fsanitize=cfi-icall -fno-sanitize-ignorelist -fsanitize-ignorelist=%t/ignorelist.txt -o - %t/ignorelist_other.c | FileCheck %s --check-prefix=IGNORELIST-CFI

// Targets without native KCFI bundle lowering run HashCFIPass in BackendUtil at
// both -O0 and -O2.
// RUN: %clang_cc1 -triple i686-unknown-linux-gnu -O0 -emit-llvm -fsanitize=ucfi-icall -o - %t/ucfi.c | FileCheck %s --check-prefix=HASHCFIPASS --implicit-check-not='[ "kcfi"'
// RUN: %clang_cc1 -triple i686-unknown-linux-gnu -O2 -emit-llvm -fsanitize=ucfi-icall -o - %t/ucfi.c | FileCheck %s --check-prefix=HASHCFIPASS --implicit-check-not='[ "kcfi"'

// End-to-end compilation on every advertised ELF target, verifying object
// emission succeeds and no .kcfi_traps section is emitted.
// RUN: %if x86-registered-target %{ %clang --target=x86_64-unknown-linux-gnu -fsanitize=ucfi -S -o - %t/ucfi.c | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps %}
// RUN: %if x86-registered-target %{ %clang --target=x86_64-unknown-linux-gnu -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if aarch64-registered-target %{ %clang --target=aarch64-unknown-linux-gnu -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if arm-registered-target %{ %clang --target=armv4-unknown-linux-gnueabi -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if arm-registered-target %{ %clang --target=armv7-unknown-linux-gnueabihf -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if arm-registered-target %{ %clang --target=armv7-unknown-linux-gnueabihf -mthumb -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if arm-registered-target %{ %clang --target=thumbv6m-none-eabi -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if riscv-registered-target %{ %clang --target=riscv32-unknown-linux-gnu -fsanitize=ucfi -S -o - %t/ucfi.c | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps %}
// RUN: %if riscv-registered-target %{ %clang --target=riscv32-unknown-linux-gnu -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if riscv-registered-target %{ %clang --target=riscv64-unknown-linux-gnu -fsanitize=ucfi -S -o - %t/ucfi.c | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps %}
// RUN: %if riscv-registered-target %{ %clang --target=riscv64-unknown-linux-gnu -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}
// RUN: %if hexagon-registered-target %{ %clang --target=hexagon-unknown-linux-musl -fsanitize=ucfi -S -o - %t/ucfi.c | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps %}
// RUN: %if hexagon-registered-target %{ %clang --target=hexagon-unknown-linux-musl -fsanitize=ucfi -c -o /dev/null %t/ucfi.c %}

// ASM: f1:

//--- ignorelist.txt
[ucfi]
fun:ignored_by_ucfi_section*
fun:ignored_by_ucfi_section_allowlisted=sanitize
[ucfi-icall]
fun:ignored_by_ucfi_icall_section
[kcfi]
fun:not_ignored_by_kcfi_section
[cfi]
fun:not_ignored_by_cfi_section

//--- ignorelist_other.c
typedef int (*fn_t)(void);

// IGNORELIST-KCFI-LABEL: define dso_local i32 @ignored_by_ucfi_section(
// IGNORELIST-CFI-LABEL: define hidden i32 @ignored_by_ucfi_section(
int ignored_by_ucfi_section(fn_t f) {
  // IGNORELIST-KCFI: call i32 %{{[^(]+}}() [ "kcfi"(
  // IGNORELIST-CFI: call i1 @llvm.type.test(
  return f();
}

// IGNORELIST-KCFI-LABEL: define dso_local i32 @ignored_by_ucfi_icall_section(
// IGNORELIST-CFI-LABEL: define hidden i32 @ignored_by_ucfi_icall_section(
int ignored_by_ucfi_icall_section(fn_t f) {
  // IGNORELIST-KCFI: call i32 %{{[^(]+}}() [ "kcfi"(
  // IGNORELIST-CFI: call i1 @llvm.type.test(
  return f();
}

//--- ucfi.c
#if !__has_feature(ucfi)
#error Missing ucfi?
#endif
#if __has_feature(kcfi)
#error Unexpected kcfi?
#endif

// CHECK: module asm
// CHECK-NEXT: ".weak __kcfi_typeid_f4"
// CHECK-NEXT: ".set __kcfi_typeid_f4, {{[0-9]+}} /* [[#%d,HASH:]] */"
// CHECK-NOT: ".weak __kcfi_typeid_f6"

typedef int (*fn_t)(void);
typedef int (*salted_fn_t)(void) __attribute__((cfi_salt("ucfi_salt")));
typedef int (*unchecked_fn_t)(void) __attribute__((cfi_unchecked_callee));

// CHECK: define dso_local i32 @f1(){{.*}} !kcfi_type ![[#TYPE:]]
int f1(void) { return 0; }

// CHECK: define dso_local i32 @f2(){{.*}} !kcfi_type ![[#TYPE2:]]
unsigned int f2(void) { return 2; }

// CHECK: define dso_local i32 @salted(){{.*}} !kcfi_type ![[#SALTED_TYPE:]]
int salted(void) __attribute__((cfi_salt("ucfi_salt"))) { return 3; }

// CHECK: define dso_local i32 @unchecked()
// CHECK-NOT: !kcfi_type
// CHECK-SAME: {
int unchecked(void) __attribute__((cfi_unchecked_callee)) { return 4; }

// CHECK-LABEL: define dso_local i32 @call(
// HASHCFIPASS-LABEL: define dso_local i32 @call(
int call(fn_t f) {
  // CHECK: call i32 %{{[^(]+}}() [ "kcfi"(i32 [[#HASH]]) ]
  // HASHCFIPASS: call void @llvm.debugtrap()
  return f();
}

// CHECK-LABEL: define dso_local i32 @call_salted(
int call_salted(salted_fn_t f) {
  // CHECK: call i32 %{{[^(]+}}() [ "kcfi"(i32 [[#%d,SALTED_HASH:]]) ]
  return f();
}

// CHECK-LABEL: define dso_local i32 @call_unchecked(
int call_unchecked(unchecked_fn_t f) {
  // CHECK: call i32 %{{[^(]+}}()
  // CHECK-NOT: [ "kcfi"
  return f();
}

// CHECK-LABEL: define dso_local i32 @no_sanitize_ucfi(
int __attribute__((no_sanitize("ucfi"))) no_sanitize_ucfi(fn_t f) {
  // CHECK: call i32 %{{[^(]+}}()
  // CHECK-NOT: [ "kcfi"
  return f();
}

// CHECK-LABEL: define dso_local i32 @no_sanitize_ucfi_icall(
int __attribute__((no_sanitize("ucfi-icall"))) no_sanitize_ucfi_icall(fn_t f) {
  // CHECK: call i32 %{{[^(]+}}()
  // CHECK-NOT: [ "kcfi"
  return f();
}

// Separate CFI modes must not disable uCFI.
// CHECK-LABEL: define dso_local i32 @no_sanitize_kcfi_keeps_ucfi(
int __attribute__((no_sanitize("kcfi"))) no_sanitize_kcfi_keeps_ucfi(fn_t f) {
  // CHECK: call i32 %{{[^(]+}}() [ "kcfi"(i32 [[#HASH]]) ]
  return f();
}

// CHECK-LABEL: define dso_local i32 @no_sanitize_cfi_keeps_ucfi(
int __attribute__((no_sanitize("cfi"))) no_sanitize_cfi_keeps_ucfi(fn_t f) {
  // CHECK: call i32 %{{[^(]+}}() [ "kcfi"(i32 [[#HASH]]) ]
  return f();
}

// IGNORELIST-LABEL: define dso_local i32 @ignored_by_ucfi_section(
int ignored_by_ucfi_section(fn_t f) {
  // IGNORELIST: call i32 %{{[^(]+}}()
  // IGNORELIST-NOT: [ "kcfi"
  return f();
}

// IGNORELIST-LABEL: define dso_local i32 @ignored_by_ucfi_section_allowlisted(
int ignored_by_ucfi_section_allowlisted(fn_t f) {
  // IGNORELIST: call i32 %{{[^(]+}}() [ "kcfi"(
  return f();
}

// IGNORELIST-LABEL: define dso_local i32 @ignored_by_ucfi_icall_section(
int ignored_by_ucfi_icall_section(fn_t f) {
  // IGNORELIST: call i32 %{{[^(]+}}()
  // IGNORELIST-NOT: [ "kcfi"
  return f();
}

// IGNORELIST-LABEL: define dso_local i32 @not_ignored_by_kcfi_section(
int not_ignored_by_kcfi_section(fn_t f) {
  // IGNORELIST: call i32 %{{[^(]+}}() [ "kcfi"(
  return f();
}

// IGNORELIST-LABEL: define dso_local i32 @not_ignored_by_cfi_section(
int not_ignored_by_cfi_section(fn_t f) {
  // IGNORELIST: call i32 %{{[^(]+}}() [ "kcfi"(
  return f();
}

// CHECK-DAG: define internal i32 @f3(){{.*}} !kcfi_type ![[#TYPE]]
static int f3(void) { return 1; }

// CHECK-DAG: declare !kcfi_type ![[#TYPE]]{{( dso_local)?}} i32 @f4()
extern int f4(void);

// CHECK: define internal i32 @f5()
// CHECK-NOT: !kcfi_type
// CHECK-SAME: {
static int f5(void) { return 2; }

// CHECK-DAG: declare !kcfi_type ![[#TYPE]]{{( dso_local)?}} i32 @f6()
extern int f6(void);

int test(void) {
  return call(f1) +
         no_sanitize_ucfi((fn_t)f2) +
         call_salted(salted) +
         call_unchecked(unchecked) +
         call(f3) +
         call(f4) +
         f5() +
         f6();
}

// CHECK-DAG: ![[#]] = !{i32 4, !"ucfi", i32 1}
// CHECK-DAG: ![[#]] = !{i32 4, !"kcfi-hash", !"xxHash64"}
// OFFSET-DAG: ![[#]] = !{i32 4, !"kcfi-offset", i32 3}
// CHECK-DAG: ![[#TYPE]] = !{i32 [[#HASH]]}
// CHECK-DAG: ![[#TYPE2]] = !{i32 [[#%d,HASH2:]]}
// CHECK-DAG: ![[#SALTED_TYPE]] = !{i32 [[#SALTED_HASH]]}

// Separate pass because FileCheck does not apply --implicit-check-not inside or
// after a trailing CHECK-DAG block.
// NO-KCFI-FLAGS-NOT: !"kcfi"
// NO-KCFI-FLAGS-NOT: !"kcfi-arity"
