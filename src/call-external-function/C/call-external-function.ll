; ModuleID = 'meu_modulo.bc'
source_filename = "meu_modulo.bc"

@format = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@hello_world = private unnamed_addr constant [14 x i8] c"Hello World!!\00", align 1
@formatint = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1

declare i32 @printf(...)

define i64 @main() {
entry:
  %retorno = alloca i64, align 8
  store i64 0, ptr %retorno, align 4
  %a = alloca i64, align 8
  store i64 10, ptr %a, align 4
  %printf = call i32 (...) @printf(ptr @format, ptr @hello_world)
  %printfint = call i32 (...) @printf(ptr @formatint, i32 23)
  br label %exit

exit:                                             ; preds = %entry
  %0 = load i64, ptr %retorno, align 4
  ret i64 %0
}
