; RUN: split-file %s %t
; RUN: not opt -S -passes=hash-cfi %t/kcfi.ll 2>&1 | FileCheck %s --check-prefix=KCFI
; RUN: not opt -S -passes=hash-cfi %t/ucfi.ll 2>&1 | FileCheck %s --check-prefix=UCFI
; RUN: not opt -S -passes=hash-cfi %t/both.ll 2>&1 | FileCheck %s --check-prefix=KCFI

; KCFI: error: -fpatchable-function-entry=N,M, where M>0 is not compatible with -fsanitize=kcfi on this target
; UCFI: error: -fpatchable-function-entry=N,M, where M>0 is not compatible with -fsanitize=ucfi on this target

;--- kcfi.ll
define void @f1(ptr noundef %x) #0 {
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

attributes #0 = { "patchable-function-prefix"="1" }

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"kcfi", i32 1}

;--- ucfi.ll
define void @f1(ptr noundef %x) #0 {
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

attributes #0 = { "patchable-function-prefix"="1" }

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", i32 1}

;--- both.ll
define void @f1(ptr noundef %x) #0 {
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

attributes #0 = { "patchable-function-prefix"="1" }

!llvm.module.flags = !{!0, !1}
!0 = !{i32 4, !"kcfi", i32 1}
!1 = !{i32 4, !"ucfi", i32 1}
