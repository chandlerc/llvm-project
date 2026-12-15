; RUN: llc -mtriple=armv7-linux-gnueabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,ARM,ARMV7 --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=armv4-unknown-linux-gnueabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,ARM,ARMV4 --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=armv4-unknown-linux-gnueabi -verify-machineinstrs -filetype=obj -o /dev/null < %s
; RUN: llc -mtriple=thumbv7-linux-gnueabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,THUMB2 --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=thumbv6m-none-eabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,THUMB1,THUMB1-V6,THUMB1-BLX --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=thumbv5te-unknown-none-eabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,THUMB1,THUMB1-PREV6,THUMB1-BLX --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=thumbv5te-unknown-none-eabi -verify-machineinstrs < %s | llvm-mc -triple=thumbv5te-unknown-none-eabi -filetype=obj -o /dev/null
; RUN: llc -mtriple=thumbv5te-unknown-none-eabi -verify-machineinstrs -filetype=obj -o /dev/null < %s
; RUN: llc -mtriple=thumbv4t-unknown-none-eabi -verify-machineinstrs < %s | FileCheck %s --check-prefixes=CHECK,THUMB1,THUMB1-PREV6,THUMB1-V4T --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=thumbv4t-unknown-none-eabi -verify-machineinstrs < %s | llvm-mc -triple=thumbv4t-unknown-none-eabi -filetype=obj -o /dev/null
; RUN: llc -mtriple=thumbv4t-unknown-none-eabi -verify-machineinstrs -filetype=obj -o /dev/null < %s

; CHECK:       .long 12345678
define void @f1(ptr noundef %x) !kcfi_type !1 {
; CHECK-LABEL: f1:
; ARM:           bic r12, r0, #1
; ARM-NEXT:      ldr r12, [r12, #-4]
; ARM-NEXT:      eor r12, r12, #78
; ARM-NEXT:      eor r12, r12, #24832
; ARM-NEXT:      eor r12, r12, #12320768
; ARM-NEXT:      eors r12, r12, #0
; ARM-NEXT:      beq .Ltmp0
; ARM-NEXT:      udf #33760
; ARM-NEXT:    .Ltmp0:
; ARMV7-NEXT:    blx r0
; ARMV4-NEXT:    mov lr, pc
; ARMV4-NEXT:    mov pc, r0
;
; THUMB2:        bic r12, r0, #1
; THUMB2-NEXT:   ldr r12, [r12, #-4]
; THUMB2-NEXT:   eor r12, r12, #78
; THUMB2-NEXT:   eor r12, r12, #24832
; THUMB2-NEXT:   eor r12, r12, #12320768
; THUMB2-NEXT:   eors r12, r12, #0
; THUMB2-NEXT:   beq.w .Ltmp0
; THUMB2-NEXT:   udf #128
; THUMB2-NEXT: .Ltmp0:
; THUMB2-NEXT:   blx r0
;
; THUMB1-V6:       mov r2, r0
; THUMB1-PREV6:    movs r2, r0
; THUMB1-NEXT:     movs r3, #1
; THUMB1-NEXT:     bics r2, r3
; THUMB1-NEXT:     subs r2, #4
; THUMB1-NEXT:     ldr r2, [r2]
; THUMB1:          cmp r2, r3
; THUMB1-NEXT:     beq .Ltmp0
; THUMB1-NEXT:     bkpt #0
; THUMB1-NEXT:   .Ltmp0:
; THUMB1-BLX-NEXT: blx r0
; THUMB1-V4T-NEXT: bl .Ltmp1
; THUMB1-V4T:    .Ltmp1:
; THUMB1-V4T-NEXT: bx r0
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 12345678}
