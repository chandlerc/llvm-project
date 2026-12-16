;; Test that llvm::setKCFIType honors the "ucfi" module flag along with
;; "kcfi-offset" and "kcfi-hash".

; RUN: split-file %s %t
; RUN: opt < %t/default.ll -passes=asan -S | FileCheck %s --check-prefixes=CHECK,XXHASH
; RUN: opt < %t/fnv.ll -passes=asan -S | FileCheck %s --check-prefixes=CHECK,FNV

; CHECK: @llvm.global_ctors = {{.*}}{ i32 1, ptr @asan.module_ctor, ptr @asan.module_ctor }

; CHECK: define internal void @asan.module_ctor()
; CHECK-SAME: #[[#ATTR:]]
; CHECK-SAME: !kcfi_type ![[#TYPE:]]

; CHECK: attributes #[[#ATTR]] = { {{.*}} "patchable-function-prefix"="3" }
; XXHASH: ![[#TYPE]] = !{i32 -1522505972}
; FNV:    ![[#TYPE]] = !{i32 1088476104}

;--- default.ll
!llvm.module.flags = !{!0, !1}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 4, !"kcfi-offset", i32 3}

;--- fnv.ll
!llvm.module.flags = !{!0, !1, !2}
!0 = !{i32 4, !"ucfi", i32 1}
!1 = !{i32 4, !"kcfi-offset", i32 3}
!2 = !{i32 4, !"kcfi-hash", !"FNV-1a"}
