CC = clang
OPT = opt

all: compile bc ll pngs obj linking-bc

compile: main.c sum.c
	$(CC) main.c sum.c -o sum-clang.exe

bc: main.c sum.c
	$(CC) -emit-llvm -c main.c -o main.bc
	$(CC) -emit-llvm -c sum.c -o sum.bc

ll: main.c sum.c
	$(CC) -fno-discard-value-names -emit-llvm -S -c main.c -o main.ll
	$(CC) -fno-discard-value-names -emit-llvm -S -c sum.c -o sum.ll

pngs: ll
	$(OPT) -passes=dot-cfg -disable-output main.ll
	dot -Tpng .main.dot -o main.ll.png

obj: bc
	llc -filetype=obj main.bc -o main.o
	llc -filetype=obj sum.bc -o sum.o
	$(CC) main.o sum.o -o sum-via-obj.exe

linking-bc: bc
	llvm-link main.bc sum.bc -o sum-linked.bc
	llc -filetype=obj sum-linked.bc -o sum-linked.o
	$(CC) sum-linked.o -o sum-via-link-bc-obj.exe

clean:
	rm -f *.exe *.o *.ll *.bc *.png .*.dot
