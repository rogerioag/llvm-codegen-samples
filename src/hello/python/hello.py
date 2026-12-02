#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main e criação de um array unidimensional como variável global e outro como local.
Será gerado um código em LLVM como este em C:

#include <stdio.h>

int main(){

	printf("Hello World!!\n");
	
	return 0;
}
'''

# Inicialização do LLVM.
# Parse the major and minor version numbers
version = [int(p) for p in llvmlite.__version__.split('.')[:2]]

# Only call initialize() on versions older than 0.45
if version < [0, 45]:
    llvm.initialize()

llvm.initialize_all_targets()
llvm.initialize_native_target()
llvm.initialize_native_asmprinter()

# Cria o módulo.
module = ir.Module('hello.bc')

module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data


# Cria um valor zero para colocar no retorno.
Zero32 = ir.Constant(ir.IntType(32), 0)

# Declara a função printf como extern.
printf_type = ir.FunctionType(ir.IntType(32), [ir.PointerType(ir.IntType(8))], var_arg=True)
printfFunction = ir.Function(module, printf_type, name="printf")

fmt_str = "Hello World!!\n\0"
fmt_bytes = bytearray(fmt_str.encode('ascii'))

# 2. Create the LLVM Constant type for an array of i8 (length of your bytearray)
fmt_type = ir.ArrayType(ir.IntType(8), len(fmt_bytes))

# 3. Create and configure the Global Variable
global_fmt = ir.GlobalVariable(module, fmt_type, name="str")
global_fmt.global_constant = True
global_fmt.initializer = ir.Constant(fmt_type, fmt_bytes)
global_fmt.linkage = 'internal'


# Declara o tipo do retorno da função main.
mainFnReturnType = ir.IntType(32)
# Cria a função main.
t_func_main = ir.FunctionType(mainFnReturnType, ())

# Declara a função main.
main = ir.Function(module, t_func_main, name='main')

# Declara os blocos de entrada e saída.
entryBlock = main.append_basic_block('entry')

endBasicBlock = main.append_basic_block('exit')

# Adiciona o bloco de entrada.
builder = ir.IRBuilder(entryBlock)




# 5. Bitcast the global variable to i8* for the builder call
voidptr_ty = ir.IntType(8).as_pointer()
fmt_arg = builder.bitcast(global_fmt, voidptr_ty)

# 6. Call printf in your builder (e.g., passing another string variable like 'c_str_val')
builder.call(printfFunction, [fmt_arg])

# Cria um salto para o bloco de saída
builder.branch(endBasicBlock)

# Adiciona o bloco de saida
builder.position_at_end(endBasicBlock)

builder.ret(ir.Constant(ir.IntType(32), 0))

arquivo = open('hello.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()