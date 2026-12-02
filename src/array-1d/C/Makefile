CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs --system-libs` `$(LLVMCFG) --ldflags`


all: array-1d.exe

array-1d.exe: array-1d.o
	$(CXX) array-1d.o -o array-1d.exe $(LDFLAGS)
	./array-1d.exe 2> array-1d.ll
	$(OPT) -passes=dot-cfg -disable-output array-1d.ll
	dot -Tpng .main.dot -o array-1d_cfg.png

array-1d.o: array-1d.c
	$(CC) -c array-1d.c -o array-1d.o $(CFLAGS)

out.ll: array-1d.exe
	./array-1d.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot

