; ModuleID = 'function-with-multiple-return-values.bc'
source_filename = "function-with-multiple-return-values.bc"

@.str = private unnamed_addr constant [35 x i8] c"Mult: %d\0ADiv: %f\0ASoma: %d\0ASub: %d\0A\00", align 1

declare i32 @printf(ptr %0, ...)

define { i32, float, i32, i32 } @func_aritmetica_multipla(i32 %a, i32 %b) {
entry:
  %mult = mul i32 %a, %b
  %a_flt = sitofp i32 %a to float
  %b_flt = sitofp i32 %b to float
  %div = fdiv float %a_flt, %b_flt
  %soma = add i32 %a, %b
  %sub = sub i32 %a, %b
  %agg0 = insertvalue { i32, float, i32, i32 } poison, i32 %mult, 0
  %agg1 = insertvalue { i32, float, i32, i32 } %agg0, float %div, 1
  %agg2 = insertvalue { i32, float, i32, i32 } %agg1, i32 %soma, 2
  %agg3 = insertvalue { i32, float, i32, i32 } %agg2, i32 %sub, 3
  br label %exit

exit:                                             ; preds = %entry
  ret { i32, float, i32, i32 } %agg3
}

define i32 @main() {
entry:
  %retorno = alloca i32, align 4
  store i32 0, ptr %retorno, align 4
  %resultado = call { i32, float, i32, i32 } @func_aritmetica_multipla(i32 50, i32 20)
  %mult = extractvalue { i32, float, i32, i32 } %resultado, 0
  %div = extractvalue { i32, float, i32, i32 } %resultado, 1
  %soma = extractvalue { i32, float, i32, i32 } %resultado, 2
  %sub = extractvalue { i32, float, i32, i32 } %resultado, 3
  %div_double = fpext float %div to double
  %0 = call i32 (ptr, ...) @printf(ptr @.str, i32 %mult, double %div_double, i32 %soma, i32 %sub)
  br label %exit

exit:                                             ; preds = %entry
  %ret_val = load i32, ptr %retorno, align 4
  ret i32 %ret_val
}
