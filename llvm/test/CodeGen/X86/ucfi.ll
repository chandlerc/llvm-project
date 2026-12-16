; RUN: split-file %s %t
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -verify-machineinstrs < %t/ucfi.ll | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -verify-machineinstrs -enable-new-pm < %t/ucfi.ll | FileCheck %s --check-prefix=ASM --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -stop-after=hash-cfi < %t/ucfi.ll | FileCheck %s --check-prefix=MIR
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -stop-after=hash-cfi -enable-new-pm < %t/ucfi.ll | FileCheck %s --check-prefix=MIR
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -verify-machineinstrs < %t/ucfi-arity.ll | FileCheck %s --check-prefix=NOARITY --implicit-check-not=.kcfi_traps
; RUN: llc -mtriple=x86_64-unknown-linux-gnu -verify-machineinstrs < %t/both.ll | FileCheck %s --check-prefix=BOTH

;; UCFI shares KCFI lowering on X86, including the __cfi_ type prefix and
;; indirect-call check sequence, but omits the kernel-specific .kcfi_traps
;; section and ignores "kcfi-arity".

;--- ucfi.ll
; ASM:       .type __cfi_f1,@function
; ASM-LABEL: __cfi_f1:
; ASM:         movl $12345678, %eax
define void @f1(ptr noundef %x) !kcfi_type !1 {
; ASM-LABEL: f1:
; ASM:       # %bb.0:
; ASM:         movl $4282621618, %r10d # imm = 0xFF439EB2
; ASM-NEXT:    addl -4(%rdi), %r10d
; ASM-NEXT:    je .Ltmp0
; ASM-NEXT:  .Ltmp1:
; ASM-NEXT:    ud2
; ASM-NEXT:  .Ltmp0:
; ASM-NEXT:    callq *%rdi

; MIR-LABEL: name: f1
; MIR: body:
; MIR:       BUNDLE{{.*}} {
; MIR-NEXT:    KCFI_CHECK $rdi, 12345678, implicit-def $r10, implicit-def $r11, implicit-def $eflags
; MIR-NEXT:    CALL64r killed $rdi, csr_64, implicit $rsp, implicit $ssp, implicit-def $rsp, implicit-def $ssp
; MIR-NEXT:  }
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 12345678}

;--- ucfi-arity.ll
;; "kcfi-arity" is ignored on "ucfi"-only modules (uses %eax, not %edx).
; NOARITY-LABEL: __cfi_f2:
; NOARITY:         movl $12345678, %eax
define i32 @f2(i32 %a, i32 %b) !kcfi_type !2 {
  %s = add i32 %a, %b
  ret i32 %s
}

!llvm.module.flags = !{!0, !1}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 4, !"kcfi-arity", i32 1}
!2 = !{i32 12345678}

;--- both.ll
;; When both "kcfi" and "ucfi" are set (e.g. after linking), "kcfi" takes
;; precedence for .kcfi_traps and "kcfi-arity".
; BOTH-LABEL: __cfi_f3:
; BOTH:         movl $12345678, %edx
; BOTH-LABEL: f3:
; BOTH:         .section .kcfi_traps,"ao",@progbits,.text
define i32 @f3(ptr noundef %x, i32 %b) !kcfi_type !3 {
  call void %x() [ "kcfi"(i32 12345678) ]
  ret i32 %b
}

!llvm.module.flags = !{!0, !1, !2}
!0 = !{i32 4, !"kcfi", i32 1}
!1 = !{i32 4, !"ucfi", i32 1}
!2 = !{i32 4, !"kcfi-arity", i32 1}
!3 = !{i32 12345678}
