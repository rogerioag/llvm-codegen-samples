CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs --system-libs` `$(LLVMCFG) --ldflags`


all: call-external-function.exe

call-external-function.exe: call-external-function.o
	$(CXX) call-external-function.o -o call-external-function.exe $(LDFLAGS)
	./call-external-function.exe 2> call-external-function.ll
	$(OPT) -passes=dot-cfg -disable-output call-external-function.ll
	dot -Tpng .main.dot -o call-external-function_cfg.png

call-external-function.o: call-external-function.c
	$(CC) -c call-external-function.c -o call-external-function.o $(CFLAGS)

out.ll: call-external-function.exe
	./call-external-function.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot

