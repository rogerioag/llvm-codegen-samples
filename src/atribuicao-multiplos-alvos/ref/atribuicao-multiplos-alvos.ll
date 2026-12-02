; ModuleID = 'atribuicao-multiplos-alvos.c'
source_filename = "atribuicao-multiplos-alvos.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

%struct.DivMod = type { i32, i32 }

@.str = private unnamed_addr constant [33 x i8] c"Atribuicao multipla: a=%d, b=%d\0A\00", align 1
@.str.1 = private unnamed_addr constant [34 x i8] c"Troca (a, b := b, a): a=%d, b=%d\0A\00", align 1
@.str.2 = private unnamed_addr constant [42 x i8] c"Tupla ((a, b) := (b, a + b)): a=%d, b=%d\0A\00", align 1
@.str.3 = private unnamed_addr constant [52 x i8] c"Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\0A\00", align 1
@.str.4 = private unnamed_addr constant [54 x i8] c"Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\0A\00", align 1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i64 @divmod_fn(i32 noundef %dividendo, i32 noundef %divisor) #0 {
entry:
  %retval = alloca %struct.DivMod, align 4
  %dividendo.addr = alloca i32, align 4
  %divisor.addr = alloca i32, align 4
  store i32 %dividendo, ptr %dividendo.addr, align 4
  store i32 %divisor, ptr %divisor.addr, align 4
  %0 = load i32, ptr %dividendo.addr, align 4
  %1 = load i32, ptr %divisor.addr, align 4
  %div = sdiv i32 %0, %1
  %quociente = getelementptr inbounds nuw %struct.DivMod, ptr %retval, i32 0, i32 0
  store i32 %div, ptr %quociente, align 4
  %2 = load i32, ptr %dividendo.addr, align 4
  %3 = load i32, ptr %divisor.addr, align 4
  %rem = srem i32 %2, %3
  %resto = getelementptr inbounds nuw %struct.DivMod, ptr %retval, i32 0, i32 1
  store i32 %rem, ptr %resto, align 4
  %4 = load i64, ptr %retval, align 4
  ret i64 %4
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
entry:
  %retval = alloca i32, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %z = alloca i32, align 4
  %q = alloca i32, align 4
  %r = alloca i32, align 4
  %tmp0 = alloca i32, align 4
  %tmp1 = alloca i32, align 4
  %tmp01 = alloca i32, align 4
  %tmp12 = alloca i32, align 4
  %tmp04 = alloca i32, align 4
  %tmp15 = alloca i32, align 4
  %dm = alloca %struct.DivMod, align 4
  store i32 0, ptr %retval, align 4
  store i32 0, ptr %a, align 4
  store i32 0, ptr %b, align 4
  store i32 0, ptr %x, align 4
  store i32 0, ptr %y, align 4
  store i32 0, ptr %z, align 4
  store i32 0, ptr %q, align 4
  store i32 0, ptr %r, align 4
  store i32 10, ptr %tmp0, align 4
  store i32 20, ptr %tmp1, align 4
  %0 = load i32, ptr %tmp0, align 4
  store i32 %0, ptr %a, align 4
  %1 = load i32, ptr %tmp1, align 4
  store i32 %1, ptr %b, align 4
  %2 = load i32, ptr %a, align 4
  %3 = load i32, ptr %b, align 4
  %call = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %2, i32 noundef %3)
  %4 = load i32, ptr %b, align 4
  store i32 %4, ptr %tmp01, align 4
  %5 = load i32, ptr %a, align 4
  store i32 %5, ptr %tmp12, align 4
  %6 = load i32, ptr %tmp01, align 4
  store i32 %6, ptr %a, align 4
  %7 = load i32, ptr %tmp12, align 4
  store i32 %7, ptr %b, align 4
  %8 = load i32, ptr %a, align 4
  %9 = load i32, ptr %b, align 4
  %call3 = call i32 (ptr, ...) @printf(ptr noundef @.str.1, i32 noundef %8, i32 noundef %9)
  %10 = load i32, ptr %b, align 4
  store i32 %10, ptr %tmp04, align 4
  %11 = load i32, ptr %a, align 4
  %12 = load i32, ptr %b, align 4
  %add = add nsw i32 %11, %12
  store i32 %add, ptr %tmp15, align 4
  %13 = load i32, ptr %tmp04, align 4
  store i32 %13, ptr %a, align 4
  %14 = load i32, ptr %tmp15, align 4
  store i32 %14, ptr %b, align 4
  %15 = load i32, ptr %a, align 4
  %16 = load i32, ptr %b, align 4
  %call6 = call i32 (ptr, ...) @printf(ptr noundef @.str.2, i32 noundef %15, i32 noundef %16)
  store i32 42, ptr %z, align 4
  store i32 42, ptr %y, align 4
  store i32 42, ptr %x, align 4
  %17 = load i32, ptr %x, align 4
  %18 = load i32, ptr %y, align 4
  %19 = load i32, ptr %z, align 4
  %call7 = call i32 (ptr, ...) @printf(ptr noundef @.str.3, i32 noundef %17, i32 noundef %18, i32 noundef %19)
  %call8 = call i64 @divmod_fn(i32 noundef 17, i32 noundef 5)
  store i64 %call8, ptr %dm, align 4
  %quociente = getelementptr inbounds nuw %struct.DivMod, ptr %dm, i32 0, i32 0
  %20 = load i32, ptr %quociente, align 4
  store i32 %20, ptr %q, align 4
  %resto = getelementptr inbounds nuw %struct.DivMod, ptr %dm, i32 0, i32 1
  %21 = load i32, ptr %resto, align 4
  store i32 %21, ptr %r, align 4
  %22 = load i32, ptr %q, align 4
  %23 = load i32, ptr %r, align 4
  %call9 = call i32 (ptr, ...) @printf(ptr noundef @.str.4, i32 noundef %22, i32 noundef %23)
  ret i32 0
}

declare i32 @printf(ptr noundef, ...) #1

attributes #0 = { noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = !{!"clang version 23.1.5"}
