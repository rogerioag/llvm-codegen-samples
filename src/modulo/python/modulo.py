import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

#Código de exemplo para criação do módulo para os códigos.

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
module = ir.Module('modulo.py')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data


# Salva o Módulo.
arquivo = open('modulo.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)


# Finaliza a execução do LLVM.
llvm.shutdown()

#Esse código não será executado pois não possui função main, mas 
#Esse código é necessário para a inicialização de todo código feito com o llvmlite.
