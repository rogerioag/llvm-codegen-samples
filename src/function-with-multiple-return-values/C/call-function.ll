; ModuleID = 'call-function.bc'
source_filename = "call-function.bc"

define i64 @soma(i64 %0, i64 %1) {
entry:
  %tmp = add i64 %0, %1
  br label %exit

exit:                                             ; preds = %entry
  ret i64 %tmp
}

define i64 @main() {
entry:
  %retorno = alloca i64, align 8
  store i64 0, ptr %retorno, align 4
  %a = alloca i64, align 8
  %b = alloca i64, align 8
  store i64 1, ptr %a, align 4
  store i64 2, ptr %b, align 4
  %0 = load i64, ptr %a, align 4
  %1 = load i64, ptr %b, align 4
  %res = call i64 @soma(i64 %0, i64 %1)
  store i64 %res, ptr %retorno, align 4
  br label %exit

exit:                                             ; preds = %entry
  %2 = load i64, ptr %retorno, align 4
  ret i64 %2
}
