; ModuleID = 'atribuicao-multiplos-alvos.bc'
source_filename = "atribuicao-multiplos-alvos.bc"

@.str.1 = private unnamed_addr constant [33 x i8] c"Atribuicao multipla: a=%d, b=%d\0A\00", align 1
@.str.2 = private unnamed_addr constant [34 x i8] c"Troca (a, b := b, a): a=%d, b=%d\0A\00", align 1
@.str.3 = private unnamed_addr constant [42 x i8] c"Tupla ((a, b) := (b, a + b)): a=%d, b=%d\0A\00", align 1
@.str.4 = private unnamed_addr constant [52 x i8] c"Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\0A\00", align 1
@.str.5 = private unnamed_addr constant [54 x i8] c"Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\0A\00", align 1

declare i32 @printf(ptr %0, ...)

define { i32, i32 } @divmod_fn(i32 %dividendo, i32 %divisor) {
entry:
  %quociente = sdiv i32 %dividendo, %divisor
  %resto = srem i32 %dividendo, %divisor
  %agg0 = insertvalue { i32, i32 } poison, i32 %quociente, 0
  %agg1 = insertvalue { i32, i32 } %agg0, i32 %resto, 1
  br label %exit

exit:                                             ; preds = %entry
  ret { i32, i32 } %agg1
}

define i32 @main() {
entry:
  %retorno = alloca i32, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %z = alloca i32, align 4
  %q = alloca i32, align 4
  %r = alloca i32, align 4
  store i32 0, ptr %retorno, align 4
  store i32 0, ptr %a, align 4
  store i32 0, ptr %b, align 4
  store i32 0, ptr %x, align 4
  store i32 0, ptr %y, align 4
  store i32 0, ptr %z, align 4
  store i32 0, ptr %q, align 4
  store i32 0, ptr %r, align 4
  store i32 10, ptr %a, align 4
  store i32 20, ptr %b, align 4
  %a_p1 = load i32, ptr %a, align 4
  %b_p1 = load i32, ptr %b, align 4
  %0 = call i32 (ptr, ...) @printf(ptr @.str.1, i32 %a_p1, i32 %b_p1)
  %swap_b = load i32, ptr %b, align 4
  %swap_a = load i32, ptr %a, align 4
  store i32 %swap_b, ptr %a, align 4
  store i32 %swap_a, ptr %b, align 4
  %a_p2 = load i32, ptr %a, align 4
  %b_p2 = load i32, ptr %b, align 4
  %1 = call i32 (ptr, ...) @printf(ptr @.str.2, i32 %a_p2, i32 %b_p2)
  %tup_a = load i32, ptr %a, align 4
  %tup_b = load i32, ptr %b, align 4
  %tup_sum = add i32 %tup_a, %tup_b
  store i32 %tup_b, ptr %a, align 4
  store i32 %tup_sum, ptr %b, align 4
  %a_p3 = load i32, ptr %a, align 4
  %b_p3 = load i32, ptr %b, align 4
  %2 = call i32 (ptr, ...) @printf(ptr @.str.3, i32 %a_p3, i32 %b_p3)
  store i32 42, ptr %z, align 4
  store i32 42, ptr %y, align 4
  store i32 42, ptr %x, align 4
  %x_p4 = load i32, ptr %x, align 4
  %y_p4 = load i32, ptr %y, align 4
  %z_p4 = load i32, ptr %z, align 4
  %3 = call i32 (ptr, ...) @printf(ptr @.str.4, i32 %x_p4, i32 %y_p4, i32 %z_p4)
  %dm_res = call { i32, i32 } @divmod_fn(i32 17, i32 5)
  %dm_q = extractvalue { i32, i32 } %dm_res, 0
  %dm_r = extractvalue { i32, i32 } %dm_res, 1
  store i32 %dm_q, ptr %q, align 4
  store i32 %dm_r, ptr %r, align 4
  %q_p5 = load i32, ptr %q, align 4
  %r_p5 = load i32, ptr %r, align 4
  %4 = call i32 (ptr, ...) @printf(ptr @.str.5, i32 %q_p5, i32 %r_p5)
  br label %exit

exit:                                             ; preds = %entry
  %ret_val = load i32, ptr %retorno, align 4
  ret i32 %ret_val
}
