; RUN: opt -S -passes=hash-cfi %s | FileCheck --check-prefixes=CHECK,NOARM %s
; RUN: %if arm-registered-target %{ opt -S -passes=hash-cfi -mtriple=thumbv7m-unknown-linux-gnu %s | FileCheck --check-prefixes=CHECK,ARM %s %}

; CHECK-LABEL: define void @f1(
define void @f1(ptr noundef %x) {
  ; ARM:        %[[#FINT:]] = ptrtoint ptr %x to i32
  ; ARM-NEXT:   %[[#FAND:]] = and i32 %[[#FINT]], -2
  ; ARM-NEXT:   %[[#FPTR:]] = inttoptr i32 %[[#FAND]] to ptr
  ; ARM-NEXT:   %[[#GEPI:]] = getelementptr inbounds i8, ptr %[[#FPTR]], i32 -4
  ; NOARM:      %[[#GEPI:]] = getelementptr inbounds i8, ptr %x, i64 -4
  ; CHECK-NEXT: %[[#LOAD:]] = load i32, ptr %[[#GEPI]], align 4
  ; CHECK-NEXT: %[[#ICMP:]] = icmp ne i32 %[[#LOAD]], 12345678
  ; CHECK-NEXT: br i1 %[[#ICMP]], label %[[#TRAP:]], label %[[#CALL:]], !prof ![[#WEIGHTS:]]
  ; CHECK:      [[#TRAP]]:
  ; CHECK-NEXT: call void @llvm.debugtrap()
  ; CHECK-NEXT: br label %[[#CALL]]
  ; CHECK:      [[#CALL]]:
  ; CHECK-NEXT: call void %x()
  ; CHECK-NOT:  [ "kcfi"(i32 12345678) ]
  call void %x() [ "kcfi"(i32 12345678) ]
  ret void
}

declare i32 @__gxx_personality_v0(...)

; CHECK-LABEL: define i32 @f2(
define i32 @f2(ptr noundef %x) personality ptr @__gxx_personality_v0 {
  ; ARM:        %[[#FINT2:]] = ptrtoint ptr %x to i32
  ; ARM-NEXT:   %[[#FAND2:]] = and i32 %[[#FINT2]], -2
  ; ARM-NEXT:   %[[#FPTR2:]] = inttoptr i32 %[[#FAND2]] to ptr
  ; ARM-NEXT:   %[[#GEPI2:]] = getelementptr inbounds i8, ptr %[[#FPTR2]], i32 -4
  ; NOARM:      %[[#GEPI2:]] = getelementptr inbounds i8, ptr %x, i64 -4
  ; CHECK-NEXT: %[[#LOAD2:]] = load i32, ptr %[[#GEPI2]], align 4
  ; CHECK-NEXT: %[[#ICMP2:]] = icmp ne i32 %[[#LOAD2]], 12345678
  ; CHECK-NEXT: br i1 %[[#ICMP2]], label %[[#TRAP2:]], label %[[#INV:]], !prof ![[#WEIGHTS]]
  ; CHECK:      [[#TRAP2]]:
  ; CHECK-NEXT: call void @llvm.debugtrap()
  ; CHECK-NEXT: br label %[[#INV]]
  ; CHECK:      [[#INV]]:
  ; CHECK-NEXT: %[[RES:.*]] = invoke i32 %x()
  ; CHECK-NOT:  [ "kcfi"(i32 12345678) ]
  ; CHECK-NEXT: to label %cont unwind label %lpad
  ; CHECK:      cont:
  ; CHECK-NEXT: %p = phi i32 [ %[[RES]], %[[#INV]] ]
  %res = invoke i32 %x() [ "kcfi"(i32 12345678) ]
          to label %cont unwind label %lpad

cont:
  %p = phi i32 [ %res, %0 ]
  ret i32 %p

lpad:
  %lp = landingpad { ptr, i32 }
          cleanup
  resume { ptr, i32 } %lp
}

!llvm.module.flags = !{!0}
!0 = !{i32 4, !"kcfi", i32 1}
; CHECK: ![[#WEIGHTS]] = !{!"branch_weights", i32 1, i32 1048575}
