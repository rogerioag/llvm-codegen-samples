#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo implementa uma função com múltiplos valores de retorno em LLVM-IR
utilizando retorno de struct por valor ({ i32, float, i32, i32 })
com as instruções insertvalue e extractvalue.

Corresponde ao LLVM-IR escrito à mão em function-with-multiple-return-values-llvm.ll:
- func_aritmetica_multipla(a, b) retorna (a * b, (float)a / (float)b, a + b, a - b)
- main() chama func_aritmetica_multipla(50, 20), extrai os 4 valores e imprime com printf.
'''

# Inicialização do LLVM.
version = [int(p) for p in llvmlite.__version__.split('.')[:2]]
if version < [0, 45]:
    llvm.initialize()

llvm.initialize_all_targets()
llvm.initialize_native_target()
llvm.initialize_native_asmprinter()

# Cria o módulo.
module = ir.Module('function-with-multiple-return-values.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Tipos básicos
i8 = ir.IntType(8)
i32 = ir.IntType(32)
flt = ir.FloatType()
dbl = ir.DoubleType()

# Tipo de retorno agregado: { i32, float, i32, i32 }
ret_struct_type = ir.LiteralStructType([i32, flt, i32, i32])

# String global de formato para o printf
fmt_str = "Mult: %d\nDiv: %f\nSoma: %d\nSub: %d\n\0"
c_fmt = ir.Constant(ir.ArrayType(i8, len(fmt_str)), bytearray(fmt_str.encode("utf8")))
global_fmt = ir.GlobalVariable(module, c_fmt.type, name=".str")
global_fmt.linkage = "private"
global_fmt.unnamed_addr = True
global_fmt.global_constant = True
global_fmt.align = 1
global_fmt.initializer = c_fmt

# Declaração da função printf da libc
t_printf = ir.FunctionType(i32, [i8.as_pointer()], var_arg=True)
printf = ir.Function(module, t_printf, name="printf")

# Cria a função func_aritmetica_multipla(i32 %a, i32 %b) -> { i32, float, i32, i32 }
t_func = ir.FunctionType(ret_struct_type, [i32, i32])
func = ir.Function(module, t_func, name="func_aritmetica_multipla")
func.args[0].name = "a"
func.args[1].name = "b"

entry_fn = func.append_basic_block(name="entry")
exit_fn = func.append_basic_block(name="exit")
builder = ir.IRBuilder(entry_fn)

a, b = func.args

# 1. Multiplicação
mult = builder.mul(a, b, name="mult")

# 2. Divisão (usando float para preservar casas decimais)
a_flt = builder.sitofp(a, flt, name="a_flt")
b_flt = builder.sitofp(b, flt, name="b_flt")
div = builder.fdiv(a_flt, b_flt, name="div")

# 3. Soma
soma = builder.add(a, b, name="soma")

# 4. Subtração
sub = builder.sub(a, b, name="sub")

# Empacota os quatro valores na struct { i32, float, i32, i32 }
agg0 = builder.insert_value(ir.Constant(ret_struct_type, ir.Undefined), mult, 0, name="agg0")
agg1 = builder.insert_value(agg0, div, 1, name="agg1")
agg2 = builder.insert_value(agg1, soma, 2, name="agg2")
agg3 = builder.insert_value(agg2, sub, 3, name="agg3")

# Salta para o bloco de saída e retorna a struct inteira por valor
builder.branch(exit_fn)
builder.position_at_start(exit_fn)
builder.ret(agg3)

# Cria a função main() -> i32
t_main = ir.FunctionType(i32, [])
main = ir.Function(module, t_main, name="main")

entry_main = main.append_basic_block(name="entry")
exit_main = main.append_basic_block(name="exit")
builder = ir.IRBuilder(entry_main)

# Aloca e inicializa retorno com 0
zero = ir.Constant(i32, 0)
retorno = builder.alloca(i32, name="retorno")
retorno.align = 4
builder.store(zero, retorno)

# Chama func_aritmetica_multipla(50, 20)
resultado = builder.call(
    func,
    [ir.Constant(i32, 50), ir.Constant(i32, 20)],
    name="resultado",
)

# Extrai cada um dos retornos da struct
res_mult = builder.extract_value(resultado, 0, name="mult")
res_div = builder.extract_value(resultado, 1, name="div")
res_soma = builder.extract_value(resultado, 2, name="soma")
res_sub = builder.extract_value(resultado, 3, name="sub")

# Converte float para double (necessário para varargs/printf na ABI C)
div_double = builder.fpext(res_div, dbl, name="div_double")

# Ponteiro para a string de formato e chamada a printf
fmt_ptr = builder.gep(global_fmt, [zero, zero], inbounds=True, name="fmt_ptr")
builder.call(printf, [fmt_ptr, res_mult, div_double, res_soma, res_sub])

# Salta para o bloco de saída e retorna 0
builder.branch(exit_main)
builder.position_at_start(exit_main)
builder.ret(builder.load(retorno, name="ret_val"))

# Salva o módulo em arquivo .ll
with open("function-with-multiple-return-values.ll", "w") as arquivo:
    arquivo.write(str(module))

print(module)

# Finaliza a execução do LLVM.
llvm.shutdown()
