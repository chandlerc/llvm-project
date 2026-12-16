; RUN: llc -mtriple=riscv64-unknown-linux-gnu -verify-machineinstrs -M no-aliases < %s | FileCheck %s --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=riscv64-unknown-linux-gnu -verify-machineinstrs -enable-new-pm -M no-aliases < %s | FileCheck %s --implicit-check-not=.kcfi_traps

;; UCFI shares KCFI lowering on RISC-V, but omits the kernel-specific
;; .kcfi_traps section.
; CHECK:       .word 12345678
define void @f1(ptr noundef %x) !kcfi_type !1 {
; CHECK-LABEL: f1:
; CHECK:       # %bb.0:
; CHECK:         lw t1, -4(a0)
; CHECK-NEXT:    lui t2, 3014
; CHECK-NEXT:    addiw t2, t2, 334
; CHECK-NEXT:    beq t1, t2, .Ltmp0
; CHECK-NEXT:  .Ltmp1:
; CHECK-NEXT:    ebreak
; CHECK-NEXT:  .Ltmp0:
; CHECK-NEXT:    jalr ra, 0(a0)
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 12345678}
