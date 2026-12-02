CC = clang
OPT = opt

all: lls pngs link compile

lls: nested-call-function.ll io.ll

nested-call-function.ll: nested-call-function.c
	$(CC) -fno-discard-value-names -c -S -emit-llvm $^

io.ll: io.c
	$(CC) -fno-discard-value-names -c -S -emit-llvm $^

pngs: nested-call-function.ll
	$(OPT) -passes=dot-cfg -disable-output nested-call-function.ll
	dot -Tpng .main.dot -o nested-call-function.ll.png

link: nested-call-function-linked.ll

nested-call-function-linked.ll: io.ll nested-call-function.ll
	llvm-link -S nested-call-function.ll io.ll -o nested-call-function-linked.ll

compile: nested-call-function-linked.ll
	$(CC) nested-call-function-linked.ll -o nested-call-function-linked.exe

clean:
	rm -f *.ll *.png .*.dot *.exe
