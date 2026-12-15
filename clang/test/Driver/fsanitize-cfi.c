// RUN: %clang --target=x86_64-linux-gnu -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=x86_64-apple-darwin10 -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=x86_64-pc-win32 -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOMFCALL
// RUN: %clang --target=x86_64-linux-gnu -fvisibility=hidden -fsanitize=cfi -fsanitize-cfi-cross-dso -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOMFCALL
// RUN: %clang --target=x86_64-linux-gnu -fvisibility=hidden -fsanitize=cfi-derived-cast -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-DCAST
// RUN: %clang --target=x86_64-linux-gnu -fvisibility=hidden -fsanitize=cfi-unrelated-cast -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-UCAST
// RUN: %clang --target=x86_64-linux-gnu -flto -fvisibility=hidden -fsanitize=cfi-nvcall -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NVCALL
// RUN: %clang --target=x86_64-linux-gnu -flto -fvisibility=hidden -fsanitize=cfi-vcall -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-VCALL
// RUN: %clang --target=arm-linux-gnu -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=aarch64-linux-gnu -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=arm-linux-android -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=arm-none-eabi -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=thumb-none-eabi -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=aarch64-linux-android -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=aarch64_be -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=riscv32 -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=riscv64 -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// RUN: %clang --target=loongarch64 -fvisibility=hidden -fsanitize=cfi -flto -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI
// CHECK-CFI: -emit-llvm-bc{{.*}}-fsanitize=cfi-derived-cast,cfi-icall,cfi-mfcall,cfi-unrelated-cast,cfi-nvcall,cfi-vcall
// CHECK-CFI-NOMFCALL: -emit-llvm-bc{{.*}}-fsanitize=cfi-derived-cast,cfi-icall,cfi-unrelated-cast,cfi-nvcall,cfi-vcall
// CHECK-CFI-DCAST: -emit-llvm-bc{{.*}}-fsanitize=cfi-derived-cast
// CHECK-CFI-UCAST: -emit-llvm-bc{{.*}}-fsanitize=cfi-unrelated-cast
// CHECK-CFI-NVCALL: -emit-llvm-bc{{.*}}-fsanitize=cfi-nvcall
// CHECK-CFI-VCALL: -emit-llvm-bc{{.*}}-fsanitize=cfi-vcall

// RUN: not %clang --target=x86_64-linux-gnu -fvisibility=hidden -flto -fsanitize=cfi-derived-cast -fno-lto -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOLTO
// CHECK-CFI-NOLTO: '-fsanitize=cfi-derived-cast' only allowed with '-flto'

// RUN: not %clang --target=x86_64-linux-gnu -flto -fsanitize=cfi-derived-cast -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOVIS
// CHECK-CFI-NOVIS: error: invalid argument '-fsanitize=cfi-derived-cast' only allowed with '-fvisibility='

// RUN: %clang --target=x86_64-pc-win32 -flto -fsanitize=cfi-derived-cast -resource-dir=%S/Inputs/resource_dir -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOVIS-NOERROR
// RUN: echo > %t.o
// RUN: %clang --target=x86_64-linux-gnu -flto -fsanitize=cfi-derived-cast -resource-dir=%S/Inputs/resource_dir %t.o -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOVIS-NOERROR
// CHECK-CFI-NOVIS-NOERROR-NOT: only allowed with

// RUN: not %clang --target=mips-unknown-linux -fsanitize=cfi-icall %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-ICALL-MIPS
// CHECK-CFI-ICALL-MIPS: error: unsupported option '-fsanitize=cfi-icall' for target 'mips-unknown-linux'

// RUN: %clang --target=hexagon-unknown-linux-musl -fsanitize=cfi-icall -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-ICALL-HEXAGON
// CHECK-CFI-ICALL-HEXAGON: "-emit-llvm-bc"
// CHECK-CFI-ICALL-HEXAGON-NOT: error: unsupported option

// RUN: not %clang --target=x86_64-apple-darwin10 -mmacos-version-min=10.7 -flto -fsanitize=cfi-vcall -fno-sanitize-trap=cfi -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOTRAP-OLD-MACOS
// CHECK-CFI-NOTRAP-OLD-MACOS: error: unsupported option '-fno-sanitize-trap=cfi-vcall' for target 'x86_64-apple-darwin10'

// RUN: %clang --target=x86_64-pc-win32 -flto -fsanitize=cfi-vcall -fno-sanitize-trap=cfi -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NOTRAP-WIN
// CHECK-CFI-NOTRAP-WIN: -emit-llvm-bc
// CHECK-CFI-NOTRAP-WIN-NOT: -fsanitize-trap=cfi

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -fsanitize-cfi-cross-dso -flto -fvisibility=hidden -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-CROSS-DSO
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -flto -fvisibility=hidden -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NO-CROSS-DSO
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -fsanitize-cfi-cross-dso -fno-sanitize-cfi-cross-dso -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-NO-CROSS-DSO
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -fno-sanitize-cfi-cross-dso -fsanitize-cfi-cross-dso -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-CROSS-DSO
// CHECK-CFI-CROSS-DSO: -emit-llvm-bc
// CHECK-CFI-CROSS-DSO: -fsanitize-cfi-cross-dso
// CHECK-CFI-NO-CROSS-DSO: -emit-llvm-bc
// CHECK-CFI-NO-CROSS-DSO-NOT: -fsanitize-cfi-cross-dso

// RUN: not %clang --target=x86_64-linux-gnu -fvisibility=hidden -fsanitize=cfi-mfcall -fsanitize-cfi-cross-dso -flto -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-MFCALL-CROSS-DSO
// CHECK-CFI-MFCALL-CROSS-DSO: '-fsanitize=cfi-mfcall' not allowed with '-fsanitize-cfi-cross-dso'

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fsanitize-cfi-icall-generalize-pointers -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-GENERALIZE-POINTERS
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-NO-CFI-GENERALIZE-POINTERS
// CHECK-CFI-GENERALIZE-POINTERS: -fsanitize-cfi-icall-generalize-pointers
// CHECK-NO-CFI-GENERALIZE-POINTERS-NOT: -fsanitize-cfi-icall-generalize-pointers

// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fsanitize-cfi-icall-generalize-pointers -fsanitize-cfi-cross-dso -fvisibility=hidden -flto -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-GENERALIZE-AND-CROSS-DSO
// CHECK-CFI-GENERALIZE-AND-CROSS-DSO: error: invalid argument '-fsanitize-cfi-cross-dso' not allowed with '-fsanitize-cfi-icall-generalize-pointers'

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-cfi-icall-generalize-pointers -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-GENERALIZE-POINTERS
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-NO-KCFI-GENERALIZE-POINTERS
// CHECK-KCFI-GENERALIZE-POINTERS: -fsanitize-cfi-icall-generalize-pointers
// CHECK-NO-KCFI-GENERALIZE-POINTERS-NOT: -fsanitize-cfi-icall-generalize-pointers

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fsanitize-cfi-canonical-jump-tables -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-CANONICAL-JUMP-TABLES
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fno-sanitize-cfi-canonical-jump-tables -fvisibility=hidden -flto -c %s -resource-dir=%S/Inputs/resource_dir -### 2>&1 | FileCheck %s --check-prefix=CHECK-NO-CFI-CANONICAL-JUMP-TABLES
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi-icall -fvisibility=hidden -flto -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-CANONICAL-JUMP-TABLES
// CHECK-CFI-CANONICAL-JUMP-TABLES: -fsanitize-cfi-canonical-jump-tables
// CHECK-NO-CFI-CANONICAL-JUMP-TABLES-NOT: -fsanitize-cfi-canonical-jump-tables

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -fsanitize-stats -flto -fvisibility=hidden -c -resource-dir=%S/Inputs/resource_dir %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-CFI-STATS
// CHECK-CFI-STATS: -fsanitize-stats

// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize=cfi -flto -fvisibility=hidden %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-NOCFI
// CHECK-KCFI-NOCFI: error: invalid argument '-fsanitize=kcfi' not allowed with '-fsanitize=cfi'

// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-trap=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-NOTRAP
// CHECK-KCFI-NOTRAP: error: unsupported argument 'kcfi' to option '-fsanitize-trap='

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI
// CHECK-KCFI: "-fsanitize=kcfi"

// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fno-sanitize-recover=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-RECOVER
// CHECK-KCFI-RECOVER: error: unsupported argument 'kcfi' to option '-fno-sanitize-recover='

// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi,function %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-FUNCTION
// CHECK-KCFI-FUNCTION: error: invalid argument '-fsanitize=kcfi' not allowed with '-fsanitize=function'

// -fsanitize-kcfi-arity is forwarded to cc1 when KCFI is enabled.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-arity %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-ARITY
// CHECK-KCFI-ARITY: "-fsanitize-kcfi-arity"

// Without -fsanitize=kcfi, -fsanitize-kcfi-arity is unused.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize-kcfi-arity %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-ARITY-UNUSED
// CHECK-KCFI-ARITY-UNUSED: warning: argument unused during compilation: '-fsanitize-kcfi-arity'

// -fsanitize-kcfi-hash= is forwarded to cc1 when KCFI is enabled.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash=FNV-1a %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-FNV
// CHECK-KCFI-HASH-FNV: "-fsanitize-kcfi-hash=FNV-1a"

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash=xxHash64 %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-XXHASH
// CHECK-KCFI-HASH-XXHASH: "-fsanitize-kcfi-hash=xxHash64"

// If -fsanitize-kcfi-hash= is given more than once, the last value wins.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash=xxHash64 -fsanitize-kcfi-hash=FNV-1a %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-LAST
// CHECK-KCFI-HASH-LAST:     "-fsanitize-kcfi-hash=FNV-1a"
// CHECK-KCFI-HASH-LAST-NOT: "-fsanitize-kcfi-hash=xxHash64"

// Invalid and empty values for -fsanitize-kcfi-hash= are diagnosed by the
// driver, including when -fsanitize=kcfi is later disabled.
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash= %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-EMPTY
// CHECK-KCFI-HASH-EMPTY: error: invalid value '' in '-fsanitize-kcfi-hash='
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash=bogus %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-BAD
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fno-sanitize=kcfi -fsanitize-kcfi-hash=bogus %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-BAD
// CHECK-KCFI-HASH-BAD: error: invalid value 'bogus' in '-fsanitize-kcfi-hash=bogus'

// Without -fsanitize=kcfi, -fsanitize-kcfi-hash= is unused.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize-kcfi-hash=FNV-1a %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-UNUSED
// CHECK-KCFI-HASH-UNUSED: warning: argument unused during compilation: '-fsanitize-kcfi-hash=FNV-1a'

// On link-only invocations, -fsanitize-kcfi-hash= should not emit an
// unused-argument warning because it belongs to f_clang_Group (even without
// -fsanitize=kcfi, so SanitizerArgs does not claim it first).
// RUN: %clang --target=x86_64-linux-gnu -fsanitize-kcfi-hash=FNV-1a %t.o -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-LINK
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fsanitize-kcfi-hash=FNV-1a %t.o -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-LINK
// CHECK-KCFI-HASH-LINK-NOT: argument unused during compilation

// Disabled -fsanitize=kcfi must not leak KCFI flags to cc1, even when another
// sanitizer remains active (avoiding the empty-Sanitizers early return).
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=null,kcfi -fno-sanitize=kcfi \
// RUN:   -fsanitize-kcfi-arity -fsanitize-kcfi-hash=FNV-1a \
// RUN:   -fsanitize-cfi-icall-generalize-pointers \
// RUN:   -fsanitize-cfi-icall-experimental-normalize-integers \
// RUN:   -Werror -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-KCFI-DISABLED \
// RUN:       --implicit-check-not=-fsanitize= \
// RUN:       --implicit-check-not=-fsanitize-kcfi-arity \
// RUN:       --implicit-check-not=-fsanitize-kcfi-hash= \
// RUN:       --implicit-check-not=-fsanitize-cfi-icall-generalize-pointers \
// RUN:       --implicit-check-not=-fsanitize-cfi-icall-experimental-normalize-integers
// CHECK-KCFI-DISABLED: "-fsanitize=null"

// -fsanitize=kcfi is incompatible with pointer authentication calls.
// RUN: not %clang --target=arm64e-apple-macos -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-PTRAUTH
// RUN: not %clang --target=arm64-apple-macos -fptrauth-calls -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-PTRAUTH
// RUN: not %clang --target=aarch64-linux-pauthtest -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-PTRAUTH
// RUN: not %clang --target=aarch64-linux -mabi=pauthtest -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-PTRAUTH
// CHECK-KCFI-PTRAUTH: error: invalid argument '-fsanitize=kcfi' not allowed with '-fptrauth-calls'

// Disabling -fptrauth-calls allows -fsanitize=kcfi again.
// RUN: %clang --target=aarch64-linux-pauthtest -fno-ptrauth-calls -fsanitize=kcfi %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-KCFI-NO-PTRAUTH \
// RUN:       --implicit-check-not=-fptrauth-calls
// CHECK-KCFI-NO-PTRAUTH: "-fsanitize=kcfi"

// Targets without hash-based CFI support reject -fsanitize=kcfi.
// RUN: not %clang --target=wasm32-unknown-unknown -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-WASM
// CHECK-KCFI-WASM: error: unsupported option '-fsanitize=kcfi' for target 'wasm32-unknown-unknown'
// RUN: not %clang --target=amdgcn-amd-amdhsa -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-AMDGPU
// CHECK-KCFI-AMDGPU: error: unsupported option '-fsanitize=kcfi' for target 'amdgcn-amd-amdhsa'
// RUN: not %clang --target=spirv64-unknown-unknown -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-SPIRV
// CHECK-KCFI-SPIRV: error: unsupported option '-fsanitize=kcfi' for target 'spirv64-unknown-unknown'
// RUN: not %clang --target=bpf -fsanitize=kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-BPF
// CHECK-KCFI-BPF: error: unsupported option '-fsanitize=kcfi' for target 'bpf'
// RUN: not %clang --target=dxil-pc-shadermodel6.0-library -fsanitize=kcfi -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-DXIL
// CHECK-KCFI-DXIL: error: unsupported option '-fsanitize=kcfi' for target 'dxilv1.0-pc-shadermodel6.0-library'
// RUN: %clang --target=x86_64-linux-gnu -x hip --offload=spirv64 --cuda-device-only -fgpu-rdc -nogpulib -nogpuinc -fsanitize=kcfi -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-KCFI-HIPSPV --implicit-check-not=-fsanitize=
// CHECK-KCFI-HIPSPV: warning: ignoring 'kcfi' in '-fsanitize=kcfi' option as it is not currently supported for target 'spirv64'
// CHECK-KCFI-HIPSPV: "-cc1" "-triple" "spirv64"

// -fsanitize=ucfi expands to -fsanitize=ucfi-icall with trapping enabled by
// default on supported ELF targets without requiring LTO.
// DEFINE: %{check-ucfi} = FileCheck %s --check-prefix=CHECK-UCFI --implicit-check-not=-emit-llvm-bc --implicit-check-not=-fsanitize-recover=
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=aarch64-linux-gnu -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=arm-linux-gnueabihf -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=thumbv7-linux-gnueabihf -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=riscv32-linux-gnu -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=riscv64-linux-gnu -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=hexagon-unknown-linux-musl -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi-icall %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=arm64e-unknown-linux-gnu -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: %clang --target=aarch64-linux-pauthtest -fno-ptrauth-calls -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi} --implicit-check-not=-fptrauth-calls
// CHECK-UCFI: "-fsanitize=ucfi-icall"
// CHECK-UCFI-SAME: "-fsanitize-trap=ucfi-icall"

// -fsanitize=ucfi accepts -fsanitize-trap=ucfi and -fno-sanitize-recover=ucfi,
// and rejects disabling traps or enabling recovery.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-trap=ucfi -fno-sanitize-recover=ucfi %s -### 2>&1 | %{check-ucfi}
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fno-sanitize-trap=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOTRAP
// CHECK-UCFI-NOTRAP: error: unsupported argument 'ucfi' to option '-fno-sanitize-trap='
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fno-sanitize-trap=ucfi-icall %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-ICALL-NOTRAP
// CHECK-UCFI-ICALL-NOTRAP: error: unsupported argument 'ucfi-icall' to option '-fno-sanitize-trap='
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-recover=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-RECOVER
// CHECK-UCFI-RECOVER: error: unsupported argument 'ucfi' to option '-fsanitize-recover='
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-recover=ucfi-icall %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-ICALL-RECOVER
// CHECK-UCFI-ICALL-RECOVER: error: unsupported argument 'ucfi-icall' to option '-fsanitize-recover='

// Shared icall options and -fsanitize-kcfi-hash= apply to -fsanitize=ucfi,
// while -fsanitize-kcfi-arity remains KCFI-only.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-cfi-icall-generalize-pointers -fsanitize-cfi-icall-experimental-normalize-integers -fsanitize-kcfi-hash=FNV-1a %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-OPTS
// CHECK-UCFI-OPTS: "-fsanitize=ucfi-icall"
// CHECK-UCFI-OPTS-SAME: "-fsanitize-cfi-icall-generalize-pointers"
// CHECK-UCFI-OPTS-SAME: "-fsanitize-cfi-icall-experimental-normalize-integers"
// CHECK-UCFI-OPTS-SAME: "-fsanitize-kcfi-hash=FNV-1a"

// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-kcfi-arity %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NO-ARITY
// CHECK-UCFI-NO-ARITY: warning: argument unused during compilation: '-fsanitize-kcfi-arity'
// CHECK-UCFI-NO-ARITY-NOT: "-fsanitize-kcfi-arity"

// Previously-enabled-then-disabled kcfi or cfi must not leak their
// mode-specific flags into a -fsanitize=ucfi compilation.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=kcfi -fno-sanitize=kcfi -fsanitize=ucfi -fsanitize-kcfi-arity -Werror -c %s -### 2>&1 \
// RUN:   | %{check-ucfi} --implicit-check-not=-fsanitize-kcfi-arity
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=cfi -fno-sanitize=cfi -fsanitize=ucfi -Werror -c %s -### 2>&1 \
// RUN:   | %{check-ucfi} --implicit-check-not=-fsanitize-cfi-canonical-jump-tables

// Disabling every leaf of -fsanitize=ucfi clears the group bit so no empty
// -fsanitize= flag or spurious target/execute-only error is emitted.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fno-sanitize=ucfi-icall -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-CLEARED --implicit-check-not=error: --implicit-check-not=-fsanitize= --implicit-check-not=-fno-sanitize-memory-param-retval
// RUN: %clang --target=aarch64-linux-gnu -fsanitize=ucfi -fno-sanitize=ucfi-icall -mexecute-only -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-CLEARED --implicit-check-not=error: --implicit-check-not=-fsanitize= --implicit-check-not=-fno-sanitize-memory-param-retval
// RUN: %clang --target=arm64-apple-macos -fsanitize=ucfi -fno-sanitize=ucfi-icall -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-CLEARED --implicit-check-not=error: --implicit-check-not=-fsanitize= --implicit-check-not=-fno-sanitize-memory-param-retval
// CHECK-UCFI-CLEARED: "-cc1"

// -fsanitize=ucfi is compatible with minimal runtime and sanitizer coverage.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize-minimal-runtime -fsanitize-coverage=func,trace-pc %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-MINRT-COV
// CHECK-UCFI-MINRT-COV: "-fsanitize-coverage-type=1"
// CHECK-UCFI-MINRT-COV-SAME: "-fsanitize=ucfi-icall"
// CHECK-UCFI-MINRT-COV-SAME: "-fsanitize-minimal-runtime"

// -fsanitize=ucfi incompatibilities.
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize=cfi -flto -fvisibility=hidden %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOCFI
// CHECK-UCFI-NOCFI: error: invalid argument '-fsanitize=ucfi' not allowed with '-fsanitize=cfi'
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi,kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOKCFI
// CHECK-UCFI-NOKCFI: error: invalid argument '-fsanitize=ucfi' not allowed with '-fsanitize=kcfi'
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi,function %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOFUNC
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi,undefined -fsanitize=function %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOFUNC
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi -fsanitize=function -fsanitize=undefined %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOFUNC
// RUN: not %clang --target=x86_64-linux-gnu -fsanitize=ucfi,undefined,function %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOFUNC
// CHECK-UCFI-NOFUNC: error: invalid argument '-fsanitize=ucfi' not allowed with '-fsanitize=function'

// Combining -fsanitize=ucfi with -fsanitize=undefined silently drops the
// implicit -fsanitize=function check.
// RUN: %clang --target=x86_64-linux-gnu -fsanitize=ucfi,undefined %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-UNDEFINED --implicit-check-not=error:
// CHECK-UCFI-UNDEFINED-NOT: {{[=,]}}function{{[,"]}}
// CHECK-UCFI-UNDEFINED: "-fsanitize=
// CHECK-UCFI-UNDEFINED-NOT: "
// CHECK-UCFI-UNDEFINED-NOT: function
// CHECK-UCFI-UNDEFINED-SAME: ucfi-icall
// CHECK-UCFI-UNDEFINED-NOT: {{[=,]}}function{{[,"]}}

// On targets with active -fptrauth-calls, -fsanitize=ucfi defers to hardware
// pointer authentication while still enforcing incompatibilities, validating
// -fsanitize-kcfi-hash=, and claiming shared icall options cleanly.
// DEFINE: %{check-ucfi-ptrauth} = FileCheck %s --check-prefix=CHECK-UCFI-PTRAUTH \
// DEFINE:   --implicit-check-not=warning: --implicit-check-not=error: \
// DEFINE:   --implicit-check-not=-fsanitize= --implicit-check-not=-fsanitize-trap= \
// DEFINE:   --implicit-check-not=-fsanitize-recover= --implicit-check-not=-fsanitize-kcfi-hash= \
// DEFINE:   --implicit-check-not=-fsanitize-cfi-icall- --implicit-check-not=-fno-sanitize-memory-param-retval
// RUN: %clang --target=arm64e-apple-macos -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi-ptrauth}
// RUN: %clang --target=arm64-apple-macos -fptrauth-calls -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi-ptrauth}
// RUN: %clang --target=aarch64-linux-pauthtest -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi-ptrauth}
// RUN: %clang --target=aarch64-linux -mabi=pauthtest -fsanitize=ucfi %s -### 2>&1 | %{check-ucfi-ptrauth}
// RUN: %clang --target=arm64e-apple-macos -fsanitize=ucfi -fsanitize-cfi-icall-generalize-pointers -fsanitize-cfi-icall-experimental-normalize-integers -fsanitize-kcfi-hash=FNV-1a -Werror %s -### 2>&1 | %{check-ucfi-ptrauth}
// CHECK-UCFI-PTRAUTH: "-fptrauth-calls"

// Deferred -fsanitize=ucfi must not leak ucfi or shared hash/icall flags even
// when another sanitizer stays active, and must still validate -fsanitize-kcfi-hash=.
// RUN: %clang --target=arm64e-apple-macos -fsanitize=ucfi,null \
// RUN:   -fsanitize-cfi-icall-generalize-pointers \
// RUN:   -fsanitize-cfi-icall-experimental-normalize-integers \
// RUN:   -fsanitize-kcfi-hash=FNV-1a -Werror -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-PTRAUTH-NULL \
// RUN:       --implicit-check-not=-fsanitize= \
// RUN:       --implicit-check-not=-fsanitize-trap= \
// RUN:       --implicit-check-not=-fsanitize-kcfi-hash= \
// RUN:       --implicit-check-not=-fsanitize-cfi-icall- \
// RUN:       --implicit-check-not='{{[=,]ucfi}}'
// CHECK-UCFI-PTRAUTH-NULL: "-fptrauth-calls"
// CHECK-UCFI-PTRAUTH-NULL-SAME: "-fsanitize=null"
// RUN: not %clang --target=arm64e-apple-macos -fsanitize=ucfi -fsanitize-kcfi-hash=bogus %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-KCFI-HASH-BAD

// When -fsanitize=ucfi is deferred to pointer authentication,
// -fsanitize=function remains compatible and active (both via undefined and
// explicitly).
// RUN: %clang --target=arm64e-apple-macos -fsanitize=ucfi,undefined -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-PTRAUTH-UNDEF \
// RUN:       --implicit-check-not=error: --implicit-check-not='{{[=,]ucfi}}'
// CHECK-UCFI-PTRAUTH-UNDEF: "-fptrauth-calls"
// CHECK-UCFI-PTRAUTH-UNDEF-SAME: "-fsanitize=
// CHECK-UCFI-PTRAUTH-UNDEF-NOT: "
// CHECK-UCFI-PTRAUTH-UNDEF-NOT: ucfi
// CHECK-UCFI-PTRAUTH-UNDEF-SAME: function
// RUN: %clang --target=arm64e-apple-macos -fsanitize=ucfi,function -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-PTRAUTH-FUNC \
// RUN:       --implicit-check-not=error: --implicit-check-not=-fsanitize= \
// RUN:       --implicit-check-not='{{[=,]ucfi}}'
// CHECK-UCFI-PTRAUTH-FUNC: "-fptrauth-calls"
// CHECK-UCFI-PTRAUTH-FUNC-SAME: "-fsanitize=function"

// Incompatibilities are still diagnosed on pointer-authentication targets.
// RUN: not %clang --target=arm64e-apple-macos -fsanitize=ucfi,kcfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOKCFI
// RUN: not %clang --target=arm64e-apple-macos -fsanitize=ucfi,cfi -flto -fvisibility=hidden %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-NOCFI

// Non-ELF targets without active -fptrauth-calls and unsupported targets reject
// -fsanitize=ucfi.
// RUN: not %clang --target=arm64e-apple-macos -fno-ptrauth-calls -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-ARM64E-NOPTR
// CHECK-UCFI-ARM64E-NOPTR: error: unsupported option '-fsanitize=ucfi' for target 'arm64e-apple-macos'
// RUN: not %clang --target=arm64-apple-macos -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-ARM64-MACOS
// CHECK-UCFI-ARM64-MACOS: error: unsupported option '-fsanitize=ucfi' for target 'arm64-apple-macos'
// RUN: not %clang --target=x86_64-apple-macos -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-X86-MACOS
// CHECK-UCFI-X86-MACOS: error: unsupported option '-fsanitize=ucfi' for target 'x86_64-apple-macos'
// RUN: not %clang --target=x86_64-pc-windows-msvc -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-WIN
// CHECK-UCFI-WIN: error: unsupported option '-fsanitize=ucfi' for target 'x86_64-pc-windows-msvc'
// RUN: not %clang --target=wasm32-unknown-unknown -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-WASM
// CHECK-UCFI-WASM: error: unsupported option '-fsanitize=ucfi' for target 'wasm32-unknown-unknown'
// RUN: not %clang --target=amdgcn-amd-amdhsa -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-AMDGPU
// CHECK-UCFI-AMDGPU: error: unsupported option '-fsanitize=ucfi' for target 'amdgcn-amd-amdhsa'
// RUN: not %clang --target=spirv64-unknown-unknown -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-SPIRV
// CHECK-UCFI-SPIRV: error: unsupported option '-fsanitize=ucfi' for target 'spirv64-unknown-unknown'
// RUN: not %clang --target=bpf -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-BPF
// CHECK-UCFI-BPF: error: unsupported option '-fsanitize=ucfi' for target 'bpf'
// RUN: not %clang --target=dxil-pc-shadermodel6.0-library -fsanitize=ucfi -c %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-DXIL
// CHECK-UCFI-DXIL: error: unsupported option '-fsanitize=ucfi' for target 'dxilv1.0-pc-shadermodel6.0-library'
// RUN: not %clang --target=mips-unknown-linux -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-MIPS
// CHECK-UCFI-MIPS: error: unsupported option '-fsanitize=ucfi' for target 'mips-unknown-linux'
// RUN: not %clang --target=loongarch64-unknown-linux-gnu -fsanitize=ucfi %s -### 2>&1 | FileCheck %s --check-prefix=CHECK-UCFI-LOONGARCH
// CHECK-UCFI-LOONGARCH: error: unsupported option '-fsanitize=ucfi' for target 'loongarch64-unknown-linux-gnu'

// Device-offload compilations report the 'ucfi' group name (not '') and do not
// forward ucfi to the device cc1 invocation.
// RUN: %clang --target=x86_64-linux-gnu -x hip --offload-arch=gfx900 --cuda-device-only -nogpulib -nogpuinc --rocm-path=%S/Inputs/rocm -fsanitize=ucfi -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-HIP-AMDGCN --implicit-check-not=-fsanitize=
// CHECK-UCFI-HIP-AMDGCN: warning: ignoring 'ucfi' in '-fsanitize=ucfi' option as it is not currently supported for target 'amdgpu-amd-amdhsa'
// CHECK-UCFI-HIP-AMDGCN: "-cc1" "-triple" "amdgpu9.00-amd-amdhsa"
// RUN: not %clang --target=x86_64-linux-gnu -x hip --offload-arch=gfx900 --cuda-device-only -nogpulib -nogpuinc --rocm-path=%S/Inputs/rocm -Xarch_device -fsanitize=ucfi -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-HIP-AMDGCN-ERR
// CHECK-UCFI-HIP-AMDGCN-ERR: error: 'ucfi' in '-fsanitize=ucfi' option is not currently supported for target 'amdgpu-amd-amdhsa'
// RUN: %clang --target=x86_64-linux-gnu -x hip --offload=spirv64 --cuda-device-only -fgpu-rdc -nogpulib -nogpuinc -fsanitize=ucfi -c %s -### 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-UCFI-HIPSPV --implicit-check-not=-fsanitize=
// CHECK-UCFI-HIPSPV: warning: ignoring 'ucfi' in '-fsanitize=ucfi' option as it is not currently supported for target 'spirv64'
// CHECK-UCFI-HIPSPV: "-cc1" "-triple" "spirv64"
