#include <stdio.h>
#include <llvm-c/Core.h>

int main( int argc, char* argv[] )
{
	LLVMContextRef context = LLVMContextCreate();
	LLVMModuleRef module = LLVMModuleCreateWithNameInContext( "ponteiros_module", context );
	LLVMBuilderRef builder = LLVMCreateBuilderInContext( context );

	LLVMTypeRef mainFnParamTypes[] = {};
	LLVMTypeRef mainFnReturnType = LLVMInt32TypeInContext( context );
	LLVMValueRef mainFn = LLVMAddFunction( module, "main", LLVMFunctionType( mainFnReturnType, mainFnParamTypes, 0, 0 ) );

	LLVMBasicBlockRef entryblock = LLVMAppendBasicBlockInContext( context, mainFn, "entry" );
	LLVMPositionBuilderAtEnd( builder, entryblock );

	// int a;
	LLVMValueRef aVar = LLVMBuildAlloca( builder, LLVMInt32TypeInContext( context ), "a" );
	
	// a = 10;
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 10, 0 ), aVar );

	// int *p;
	// Com ponteiros opacos (opaque pointers) do LLVM 15+, todos os ponteiros são do mesmo tipo (ptr).
	// Mas a API antiga LLVMPointerTypeInContext ainda pode ser usada.
	LLVMTypeRef ptrType = LLVMPointerTypeInContext(context, 0);
	LLVMValueRef pVar = LLVMBuildAlloca( builder, ptrType, "p" );

	// p = &a; (o próprio alloca retorna um ponteiro, então aVar já é um ponteiro para a)
	LLVMBuildStore( builder, aVar, pVar );

	// *p = 20;
	// Carrega o ponteiro que está armazenado em pVar
	LLVMValueRef pLoad = LLVMBuildLoad2( builder, ptrType, pVar, "p_val" );
	// Armazena 20 no endereço apontado
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 20, 0 ), pLoad );

	// return a;
	LLVMValueRef aLoad = LLVMBuildLoad2( builder, LLVMInt32TypeInContext( context ), aVar, "a_val" );
	LLVMBuildRet( builder, aLoad );

	LLVMDumpModule(module);
	
	LLVMDisposeBuilder(builder);
	LLVMDisposeModule(module);
	LLVMContextDispose(context);
	
	return 0;
}
