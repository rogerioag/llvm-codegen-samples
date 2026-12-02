; ModuleID = 'retorno-multiplo.c'
source_filename = "retorno-multiplo.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

@.str = private unnamed_addr constant [35 x i8] c"Mult: %d\0ADiv: %f\0ASoma: %d\0ASub: %d\0A\00", align 1

define { i32, float, i32, i32 } @func_aritmetica_multipla(i32 %a, i32 %b) {
entry:
    ; 1. Multiplicação
    %mult = mul i32 %a, %b

    ; 2. Divisão (usando float para preservar casas decimais)
    %a_flt = sitofp i32 %a to float
    %b_flt = sitofp i32 %b to float
    %div = fdiv float %a_flt, %b_flt

    ; 3. Soma
    %soma = add i32 %a, %b

    ; 4. Subtração
    %sub = sub i32 %a, %b

    ; Empacota os quatro valores na struct { i32, float, i32, i32 }
    %agg0 = insertvalue { i32, float, i32, i32 } poison, i32 %mult, 0
    %agg1 = insertvalue { i32, float, i32, i32 } %agg0, float %div, 1
    %agg2 = insertvalue { i32, float, i32, i32 } %agg1, i32 %soma, 2
    %agg3 = insertvalue { i32, float, i32, i32 } %agg2, i32 %sub, 3

    ; Retorna a struct inteira por valor
    ret { i32, float, i32, i32 } %agg3
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
  %1 = alloca i32, align 4
  store i32 0, ptr %1, align 4

  ; Chama a função que retorna os 4 valores
  %resultado = call { i32, float, i32, i32 } @func_aritmetica_multipla(i32 50, i32 20)

  ; Extrai cada um dos retornos da struct
  %mult = extractvalue { i32, float, i32, i32 } %resultado, 0
  %div  = extractvalue { i32, float, i32, i32 } %resultado, 1
  %soma = extractvalue { i32, float, i32, i32 } %resultado, 2
  %sub  = extractvalue { i32, float, i32, i32 } %resultado, 3

  ; Converte float para double (necessário para varargs/printf na ABI C)
  %div_double = fpext float %div to double

  ; Imprime os quatro valores retornados
  call i32 (ptr, ...) @printf(ptr @.str, i32 %mult, double %div_double, i32 %soma, i32 %sub)
    
  ret i32 0
}

; Declaração da função printf da libc
declare i32 @printf(ptr, ...)

attributes #0 = { noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"clang version 22.1.8"}
