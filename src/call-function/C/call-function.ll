; ModuleID = 'call-function.bc'
source_filename = "call-function.bc"

define i32 @soma(i32 %0, i32 %1) {
entry:
  %a_addr = alloca i32, align 4
  %b_addr = alloca i32, align 4
  store i32 %0, ptr %a_addr, align 4
  store i32 %1, ptr %b_addr, align 4
  %a_load = load i32, ptr %a_addr, align 4
  %b_load = load i32, ptr %b_addr, align 4
  %add_temp = add i32 %a_load, %b_load
  br label %exit

exit:                                             ; preds = %entry
  ret i32 %add_temp
}

define i32 @main() {
entry:
  %retorno = alloca i32, align 4
  store i32 0, ptr %retorno, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store i32 1, ptr %a, align 4
  store i32 2, ptr %b, align 4
  %res = alloca i32, align 4
  %0 = load i32, ptr %a, align 4
  %1 = load i32, ptr %b, align 4
  %res_call = call i32 @soma(i32 %0, i32 %1)
  store i32 %res_call, ptr %res, align 4
  br label %exit

exit:                                             ; preds = %entry
  %ret_temp = load i32, ptr %res, align 4
  ret i32 %ret_temp
}
