#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main no qual executa um "for".
Será gerado um código em LLVM como este em C:

int main(){

	int i = 0;
	int a = 1;

	for(i=0; i < 1024; i++) {
		a = i;
	}
		
	return 0;
}
'''

global builder


# Inicialização do LLVM.

def initialize_llvm():
    # Parse the major and minor version numbers
    version = [int(p) for p in llvmlite.__version__.split('.')[:2]]

    # Only call initialize() on versions older than 0.45
    if version < [0, 45]:
        llvm.initialize()

    llvm.initialize_all_targets()
    llvm.initialize_native_target()
    llvm.initialize_native_asmprinter()

# Cria o módulo.
def criar_modulo(file_name):
    module = ir.Module(file_name)
    module.triple = llvm.get_process_triple()
    target = llvm.Target.from_triple(module.triple)
    target_machine = target.create_target_machine()
    module.data_layout = target_machine.target_data

    return module


def declara_e_atribui(name: str, _type: ir.Type, value) -> ir.AllocaInstr:
    global builder

    temp = builder.alloca(_type, name=name)

    # Alinhamento de 4 bytes
    temp.align = 4

    # Cria uma constante pra armazenar o valor passado
    constant = ir.Constant(_type, value)

    # Armazena a constante na variável criada
    builder.store(constant, temp)

    return temp


def incrementa_var(var, value: int):
    global builder

    # Carrega valor da variável
    _var = builder.load(var)

    # Cria constante de decremento
    constant = ir.Constant(ir.IntType(32), value)

    # Efetua subtração
    result = builder.add(_var, constant)

    # Salva o resultado da subtração na variável
    builder.store(result, var)


def main():
    global builder

    # Inicializa o LLVM.abs
    initialize_llvm()

    # Cria o módulo.
    modulo = criar_modulo("for.bc")

    # Declaração da função 'main'.
    main_type = ir.FunctionType(ir.IntType(32), [])
    main = ir.Function(modulo, main_type, "main")

    # Cria blocos de entrada e saída
    entryBlock = main.append_basic_block("entry")
    endBasicBlock = main.append_basic_block("exit")

    # Acessa o bloco de entrada
    builder = ir.IRBuilder(entryBlock)

    # aloca retorno.
    ret = builder.alloca(ir.IntType(32), name='retorno')
    ret.align = 4

    # int i = 0
    i = declara_e_atribui("i", ir.IntType(32), 0)
    # int a = 1
    a = declara_e_atribui("a", ir.IntType(32), 0)

    # Cria blocos de condição, execução avaliando a expressão dada, e finalização
    bloco_condicao_for = main.append_basic_block("loop.cond")
    bloco_exec_for = main.append_basic_block("loop.body")
    bloco_inc_for = main.append_basic_block("loop.inc")
    bloco_final_for = main.append_basic_block("loop.end")

    # Salta do bloco principal para o bloco de condição do for
    builder.branch(bloco_condicao_for)

    # Entra no bloco de condição
    builder = ir.IRBuilder(bloco_condicao_for)

    # Faz a comparação de i < 1024
    comparacao = builder.icmp_signed("<", builder.load(i), ir.Constant(ir.IntType(32), 1024))

    # Salto para o bloco de execução caso a condição for verdadeira, ou de saída se falso
    builder.cbranch(comparacao, bloco_exec_for, bloco_final_for)

    # Entra no bloco de execução
    builder = ir.IRBuilder(bloco_exec_for)
    #carrega i
    i_temp = builder.load(i, "")
    # Armazena o i em a
    builder.store(i_temp, a)
    builder.branch(bloco_inc_for)

    builder = ir.IRBuilder(bloco_inc_for)
    # i++
    incrementa_var(i, 1)

    # Salta para o bloco de condição (loop)
    builder.branch(bloco_condicao_for)

    # Salta para o bloco de saída do for
    builder = ir.IRBuilder(bloco_final_for)

    # Cria um salto para o bloco de saída
    builder.branch(endBasicBlock)

    # Adiciona o bloco de saida
    builder.position_at_end(endBasicBlock)

    # return 0;
    builder.ret(ir.Constant(ir.IntType(32), 0))

    arquivo = open('for.ll', 'w')
    arquivo.write(str(modulo))
    arquivo.close()
    print(modulo)

    # Shutdown.
    # Finaliza a execução do LLVM.
    llvm.shutdown()

if __name__ == "__main__":
    main()
