; ModuleID = 'meu_modulo'
source_filename = "meu_modulo"

define i64 @main() {
entry:
  %retorno = alloca i64, align 8
  store i64 0, ptr %retorno, align 4
  %i = alloca i64, align 8
  store i64 0, ptr %i, align 4
  br label %predicate

predicate:                                        ; preds = %inc_var, %entry
  %i1 = load i64, ptr %i, align 4
  %for_test = icmp slt i64 %i1, 1024
  br i1 %for_test, label %body, label %endloop

body:                                             ; preds = %predicate
  store i64 11, ptr %retorno, align 4
  br label %inc_var

inc_var:                                          ; preds = %body
  %0 = load i64, ptr %i, align 4
  %i_inc = add i64 %0, 1
  store i64 %i_inc, ptr %i, align 4
  br label %predicate

endloop:                                          ; preds = %predicate
  br label %exit

exit:                                             ; preds = %endloop
  %1 = load i64, ptr %retorno, align 4
  ret i64 %1
}
