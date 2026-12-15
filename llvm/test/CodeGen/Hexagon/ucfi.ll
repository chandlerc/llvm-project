; RUN: llc -mtriple=hexagon -verify-machineinstrs < %s | FileCheck %s --implicit-check-not=.kcfi_traps

;; UCFI shares KCFI lowering on Hexagon, but omits the kernel-specific
;; .kcfi_traps section.
; CHECK:       .word 12345678
define void @f1(ptr noundef %x) !kcfi_type !1 {
; CHECK-LABEL: f1:
; CHECK:         r{{[0-9]+}} = ##12345678
; CHECK-NEXT:    r{{[0-9]+}} = memw(r0+#-4)
; CHECK-NEXT:    }
; CHECK-NEXT:    {
; CHECK-NEXT:      p0 = cmp.eq(r{{[0-9]+}},r{{[0-9]+}}); if (p0.new) jump:t
; CHECK-NEXT:    }
; CHECK:         {
; CHECK-NEXT:      r{{[0-9]+}}:{{[0-9]+}} = memd(##3134984174)
; CHECK-NEXT:    }
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 12345678}
