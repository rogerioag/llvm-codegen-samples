#include <stdio.h>
#include <llvm-c/Core.h>

int main( int argc, char* argv[] )
{
	LLVMContextRef context = LLVMContextCreate();
	LLVMModuleRef module = LLVMModuleCreateWithNameInContext( "struct_module", context );
	LLVMBuilderRef builder = LLVMCreateBuilderInContext( context );

	// Criação do tipo struct { int, int }
	LLVMTypeRef structElements[] = { LLVMInt32TypeInContext(context), LLVMInt32TypeInContext(context) };
	LLVMTypeRef structType = LLVMStructTypeInContext(context, structElements, 2, 0);

	LLVMTypeRef mainFnParamTypes[] = {};
	LLVMTypeRef mainFnReturnType = LLVMInt32TypeInContext( context );
	LLVMValueRef mainFn = LLVMAddFunction( module, "main", LLVMFunctionType( mainFnReturnType, mainFnParamTypes, 0, 0 ) );

	LLVMBasicBlockRef entryblock = LLVMAppendBasicBlockInContext( context, mainFn, "entry" );
	LLVMPositionBuilderAtEnd( builder, entryblock );

	// struct Ponto p;
	LLVMValueRef pVar = LLVMBuildAlloca( builder, structType, "p" );

	// Índices para GEP: o primeiro é sempre 0 (deslocamento a partir do ponteiro da struct em si)
	LLVMValueRef zeroIdx = LLVMConstInt( LLVMInt32TypeInContext(context), 0, 0 );
	
	// p.x = 10;
	LLVMValueRef idx_x = LLVMConstInt( LLVMInt32TypeInContext(context), 0, 0 );
	LLVMValueRef indices_x[] = { zeroIdx, idx_x };
	LLVMValueRef pxPtr = LLVMBuildGEP2( builder, structType, pVar, indices_x, 2, "px_ptr" );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext(context), 10, 0 ), pxPtr );

	// p.y = 20;
	LLVMValueRef idx_y = LLVMConstInt( LLVMInt32TypeInContext(context), 1, 0 );
	LLVMValueRef indices_y[] = { zeroIdx, idx_y };
	LLVMValueRef pyPtr = LLVMBuildGEP2( builder, structType, pVar, indices_y, 2, "py_ptr" );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext(context), 20, 0 ), pyPtr );

	// return p.x + p.y;
	LLVMValueRef pxVal = LLVMBuildLoad2( builder, LLVMInt32TypeInContext(context), pxPtr, "px_val" );
	LLVMValueRef pyVal = LLVMBuildLoad2( builder, LLVMInt32TypeInContext(context), pyPtr, "py_val" );
	
	LLVMValueRef sum = LLVMBuildAdd( builder, pxVal, pyVal, "sum" );
	LLVMBuildRet( builder, sum );

	LLVMDumpModule(module);
	
	LLVMDisposeBuilder(builder);
	LLVMDisposeModule(module);
	LLVMContextDispose(context);
	
	return 0;
}
