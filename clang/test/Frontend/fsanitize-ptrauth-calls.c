// RUN: not %clang_cc1 -triple aarch64-unknown-linux-gnu -fptrauth-calls -fsanitize=kcfi -emit-llvm -o /dev/null %s 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI
// CHECK-KCFI: error: invalid argument '-fsanitize=kcfi' not allowed with '-fptrauth-calls'

void f(void (*fn)(void)) { fn(); }
