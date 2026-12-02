CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: function-with-multiple-return-values.exe

function-with-multiple-return-values.exe: function-with-multiple-return-values.o
	$(CXX) function-with-multiple-return-values.o -o function-with-multiple-return-values.exe $(LDFLAGS)
	./function-with-multiple-return-values.exe 2> function-with-multiple-return-values.ll
	$(OPT) -passes=dot-cfg -disable-output function-with-multiple-return-values.ll
	dot -Tpng .main.dot -o function-with-multiple-return-values_cfg.png

function-with-multiple-return-values.o: function-with-multiple-return-values.c
	$(CC) -c function-with-multiple-return-values.c -o function-with-multiple-return-values.o $(CFLAGS)

out.ll: function-with-multiple-return-values.exe
	./function-with-multiple-return-values.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot
