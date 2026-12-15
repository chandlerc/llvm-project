; RUN: not opt -passes=verify < %s 2>&1 | FileCheck %s

; CHECK: ucfi metadata requires constant integer argument
!llvm.module.flags = !{!0}
!0 = !{i32 4, !"ucfi", !"not-an-int"}
