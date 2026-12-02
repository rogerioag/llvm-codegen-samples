CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs --system-libs` `$(LLVMCFG) --ldflags`


all: call-function.exe

call-function.exe: call-function.o
	$(CXX) call-function.o -o call-function.exe $(LDFLAGS)
	./call-function.exe 2> call-function.ll
	$(OPT) -passes=dot-cfg -disable-output call-function.ll
	dot -Tpng .main.dot -o $^-main_cfg.png
	dot -Tpng .soma.dot -o $^-soma_cfg.png

call-function.o: call-function.c
	$(CC) -c call-function.c -o call-function.o $(CFLAGS)

out.ll: call-function.exe
	./call-external-function.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot
