#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main e criação de um array unidimensional como variável global e outro como local.
Será gerado um código em LLVM como este em C:

int main(){

	int i = 0;
	int a = 0;

	do{
		a = 5;
		i =  i + 1;
	} while(i < 1024);
		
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
module = ir.Module('do-while.bc')

module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Declara função
func = ir.FunctionType(ir.IntType(32), ())

# Cria o cabeçalho da função main
main = ir.Function(module, func, name='main')

# Cria o corpo da função main
entryBlock = main.append_basic_block('entry')
endBasicBlock = main.append_basic_block('exit')

builder = ir.IRBuilder(entryBlock)

# Aloca variável do tipo inteiro
ret = builder.alloca(ir.IntType(32), name='retorno')
i = builder.alloca(ir.IntType(32), name='i')
a = builder.alloca(ir.IntType(32), name='a')

# Define o alinhamento
ret.align = 4
i.align = 4
a.align = 4

# Define variável com valor 1z
builder.store(ir.Constant(ir.IntType(32), 0), ret)
builder.store(ir.Constant(ir.IntType(32), 0), i)
builder.store(ir.Constant(ir.IntType(32), 0), a)

loop_body = builder.append_basic_block('loop.body')
loop_cond = builder.append_basic_block('loop.cond')
loop_inc = main.append_basic_block("loop.inc")
loop_end = builder.append_basic_block('loop.end')

# Pula para o laço do loop
builder.branch(loop_body)

# Posiciona no inicio do bloco do loop e define o que o loop irá executar
builder.position_at_end(loop_body)
builder.store(ir.Constant(ir.IntType(32), 5), a)

builder.branch(loop_inc)

builder.position_at_end(loop_inc)
inc = builder.add(builder.load(i), ir.Constant(ir.IntType(32), 1))
builder.store(inc, i)

# Pula para o laço de validação
builder.branch(loop_cond)

# Posiciona no inicio do bloco de validação e define o que o loop de validação irá executar
builder.position_at_end(loop_cond)

i_loaded = builder.load(i, 'i', align=4)
aux_number = ir.Constant(ir.IntType(32), 1024)

# Gera a expressão de comparação
expression = builder.icmp_signed('<', i_loaded, aux_number, name='comp')

# Compara se a expressão é verdadeira ou não, caso for pula para o bloco do loop, caso contrário pula para o bloco do loop end
builder.cbranch(expression, loop_body, loop_end)

# Posiciona no inicio do bloco do fim do loop (saída do laço) e define o que o será executado após o fim (o resto do programa)  
builder.position_at_end(loop_end)

# Cria um salto para o bloco de saída
builder.branch(endBasicBlock)

# Adiciona o bloco de saida
builder.position_at_end(endBasicBlock)

# Retorna.
# builder.ret(builder.load(ret, 'retorno'))
builder.ret(ir.Constant(ir.IntType(32), 0))

# Open e print módulo
arquivo = open('do-while.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()
