; ModuleID = 'struct.c'
source_filename = "struct.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

%struct.Ponto = type { i32, i32 }

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
entry:
  %retval = alloca i32, align 4
  %p = alloca %struct.Ponto, align 4
  store i32 0, ptr %retval, align 4
  %x = getelementptr inbounds nuw %struct.Ponto, ptr %p, i32 0, i32 0
  store i32 10, ptr %x, align 4
  %y = getelementptr inbounds nuw %struct.Ponto, ptr %p, i32 0, i32 1
  store i32 20, ptr %y, align 4
  %x1 = getelementptr inbounds nuw %struct.Ponto, ptr %p, i32 0, i32 0
  %0 = load i32, ptr %x1, align 4
  %y2 = getelementptr inbounds nuw %struct.Ponto, ptr %p, i32 0, i32 1
  %1 = load i32, ptr %y2, align 4
  %add = add nsw i32 %0, %1
  ret i32 %add
}

attributes #0 = { noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"clang version 22.1.8"}
