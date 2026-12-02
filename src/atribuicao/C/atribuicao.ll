; ModuleID = 'meu_modulo.bc'
source_filename = "meu_modulo.bc"

@a = common global i32 0, align 4
@b = common global i32 0, align 4
@c = common global i32 0, align 4

define i32 @main() {
entry:
  %retorno = alloca i32, align 4
  store i32 0, ptr %retorno, align 4
  store i32 1, ptr @a, align 4
  store i32 2, ptr @b, align 4
  %0 = load i32, ptr @a, align 4
  %1 = load i32, ptr @b, align 4
  %temp = add i32 %0, %1
  store i32 %temp, ptr @c, align 4
  br label %exit

exit:                                             ; preds = %entry
  %2 = load i32, ptr %retorno, align 4
  ret i32 %2
}
