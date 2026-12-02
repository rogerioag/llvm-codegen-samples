CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: array-2d.exe

array-2d.exe: array-2d.o
	$(CXX) array-2d.o -o array-2d.exe $(LDFLAGS)
	./array-2d.exe 2> array-2d.ll
	$(OPT) -passes=dot-cfg -disable-output array-2d.ll
	dot -Tpng .main.dot -o array-2d_cfg.png

array-2d.o: array-2d.c
	$(CC) -c array-2d.c -o array-2d.o $(CFLAGS)

out.ll: array-2d.exe
	./array-2d.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot
