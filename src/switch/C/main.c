#include <stdio.h>
#include <llvm-c/Core.h>

int main( int argc, char* argv[] )
{
	LLVMContextRef context = LLVMContextCreate();
	LLVMModuleRef module = LLVMModuleCreateWithNameInContext( "switch_module", context );
	LLVMBuilderRef builder = LLVMCreateBuilderInContext( context );

	LLVMTypeRef mainFnParamTypes[] = {};
	LLVMTypeRef mainFnReturnType = LLVMInt32TypeInContext( context );
	LLVMValueRef mainFn = LLVMAddFunction( module, "main", LLVMFunctionType( mainFnReturnType, mainFnParamTypes, 0, 0 ) );

	LLVMBasicBlockRef entryblock = LLVMAppendBasicBlockInContext( context, mainFn, "entry" );
	LLVMBasicBlockRef case1block = LLVMAppendBasicBlockInContext( context, mainFn, "case1" );
	LLVMBasicBlockRef case2block = LLVMAppendBasicBlockInContext( context, mainFn, "case2" );
	LLVMBasicBlockRef defaultblock = LLVMAppendBasicBlockInContext( context, mainFn, "default" );
	LLVMBasicBlockRef mergeblock = LLVMAppendBasicBlockInContext( context, mainFn, "merge" );

	LLVMPositionBuilderAtEnd( builder, entryblock );
	LLVMValueRef aVar = LLVMBuildAlloca( builder, LLVMInt32TypeInContext( context ), "a" );
	LLVMValueRef bVar = LLVMBuildAlloca( builder, LLVMInt32TypeInContext( context ), "b" );
	
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 2, 0 ), aVar );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 0, 0 ), bVar );

	LLVMValueRef aLoad = LLVMBuildLoad2( builder, LLVMInt32TypeInContext( context ), aVar, "a_val" );
	
	LLVMValueRef switchInst = LLVMBuildSwitch( builder, aLoad, defaultblock, 2 );
	LLVMAddCase( switchInst, LLVMConstInt( LLVMInt32TypeInContext( context ), 1, 0 ), case1block );
	LLVMAddCase( switchInst, LLVMConstInt( LLVMInt32TypeInContext( context ), 2, 0 ), case2block );

	LLVMPositionBuilderAtEnd( builder, case1block );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 10, 0 ), bVar );
	LLVMBuildBr( builder, mergeblock );

	LLVMPositionBuilderAtEnd( builder, case2block );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 20, 0 ), bVar );
	LLVMBuildBr( builder, mergeblock );

	LLVMPositionBuilderAtEnd( builder, defaultblock );
	LLVMBuildStore( builder, LLVMConstInt( LLVMInt32TypeInContext( context ), 30, 0 ), bVar );
	LLVMBuildBr( builder, mergeblock );

	LLVMPositionBuilderAtEnd( builder, mergeblock );
	LLVMValueRef bLoad = LLVMBuildLoad2( builder, LLVMInt32TypeInContext( context ), bVar, "b_val" );
	LLVMBuildRet( builder, bLoad );

	LLVMDumpModule(module);
	
	LLVMDisposeBuilder(builder);
	LLVMDisposeModule(module);
	LLVMContextDispose(context);
	
	return 0;
}
