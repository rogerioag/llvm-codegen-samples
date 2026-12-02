#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main, uma função inteira "soma" que aceita 2 parâmetros inteiros e uma função "teste" que não retorna nada.
Será gerado um código em LLVM como este em C:

int soma (int a, int b){
	return a + b;
}

int main(){
	int a = 1;
	int b = 2;

	int res = soma(a,b);
	
	return res;
}
'''

# Only call initialize() on versions older than 0.45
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
module = ir.Module('call-function.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Cria o cabeçalho da função soma
t_soma = ir.FunctionType(ir.IntType(32), [ir.IntType(32), ir.IntType(32)])
soma = ir.Function(module, t_soma, 'soma')
soma.args[0].name = 'a' #Esses nomes atribuidos são os mesmos nomes usados na declaração das variaveis usadas, ver linhas 96 e 100
soma.args[1].name = 'b'

# Cria os blocos de entrada e saidaa da função soma
entryBlock = soma.append_basic_block('entry')
endBasicBlock = soma.append_basic_block('exit')

#Adiciona o bloco de entrada
builder = ir.IRBuilder(entryBlock)

a = builder.alloca(ir.IntType(32), name='a_addr')
b = builder.alloca(ir.IntType(32), name='b_addr')

builder.store(soma.args[0], a)
builder.store(soma.args[1], b)

ref_a = builder.load(a, name='a_load')
ref_b = builder.load(b, name='b_load')

#Realiza a operação de soma
add_t = builder.add(ref_a, ref_b, name='add_temp')

#Pula para o bloco de saida
builder.branch(endBasicBlock)

#Posiciona na saida da funçao
builder.position_at_start(endBasicBlock)
#Retorna o resultado da soma (add_t já é um valor i32, não um ponteiro,
#então não precisa de load; o bloco 'entry' domina 'exit', logo add_t é visível aqui)

builder.ret(add_t)

# Cria o cabeçalho da função main
t_main = ir.FunctionType(ir.IntType(32), [])
main = ir.Function(module, t_main, 'main')

# Cria o bloco de entrada e saida da main
entryBlockMain = main.append_basic_block('entry')
endBasicBlockMain = main.append_basic_block('exit')

#Adiciona o bloco de entrada
builder = ir.IRBuilder(entryBlockMain)

retorno = builder.alloca(ir.IntType(32), name='retorno')

builder.store(ir.Constant(ir.IntType(32), 0), retorno)

# int a = 1;
a = builder.alloca(ir.IntType(32), name='a')
# int b = 2;
b = builder.alloca(ir.IntType(32), name='b')

builder.store(ir.Constant(ir.IntType(32), 1), a)
builder.store(ir.Constant(ir.IntType(32), 2), b)

# int res = soma(a,b);
res = builder.alloca(ir.IntType(32), name='res')

res_call = builder.call(soma, [builder.load(a), builder.load(b)], name='res_call')
builder.store(res_call, res)

#Pula para o bloco de saida
builder.branch(endBasicBlockMain)

#Adiciona o bloco de saida
builder.position_at_start(endBasicBlockMain)

# return res;
returnVal_temp = builder.load(res, name='ret_temp', align=4)
builder.ret(returnVal_temp)

arquivo = open('call-function.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()
