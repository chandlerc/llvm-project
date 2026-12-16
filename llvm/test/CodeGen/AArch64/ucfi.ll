; RUN: llc -mtriple=aarch64-unknown-linux-gnu -verify-machineinstrs < %s | FileCheck %s --check-prefix=ASM
; RUN: llc -mtriple=aarch64-unknown-linux-gnu -verify-machineinstrs -global-isel < %s | FileCheck %s --check-prefix=ASM
; RUN: llc -mtriple=aarch64-unknown-linux-gnu -stop-after=hash-cfi < %s | FileCheck %s --check-prefix=MIR

; ASM:       .word 12345678
define void @f1(ptr noundef %x) !kcfi_type !1 {
; ASM-LABEL: f1:
; ASM:       // %bb.0:
; ASM:         ldur w16, [x0, #-4]
; ASM-NEXT:    movk w17, #24910
; ASM-NEXT:    movk w17, #188, lsl #16
; ASM-NEXT:    cmp w16, w17
; ASM-NEXT:    b.eq .Ltmp0
; ASM-NEXT:    brk #0x8220
; ASM-NEXT:  .Ltmp0:
; ASM-NEXT:    blr x0

; MIR-LABEL: name: f1
; MIR: body:
; MIR:       BUNDLE{{.*}} {
; MIR-NEXT:    KCFI_CHECK $x0, 12345678, implicit-def $x9, implicit-def $x16, implicit-def $x17, implicit-def $nzcv
; MIR-NEXT:    BLR killed $x0, csr_aarch64_aapcs,{{.*}}
; MIR-NEXT:  }
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 12345678}
