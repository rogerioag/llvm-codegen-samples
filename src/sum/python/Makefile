PY = python
CC = clang
OPT = opt

all: lls pngs exe

lls: main.ll sum.ll

main.ll: main.py
	$(PY) main.py

sum.ll: sum.py
	$(PY) sum.py

main-sum.ll: main.ll sum.ll
	llvm-link main.ll sum.ll -S -o main-sum.ll

pngs: main-sum.ll
	$(OPT) -passes=dot-cfg -disable-output main-sum.ll
	dot -Tpng .main.dot -o main-sum.ll.png

exe: main-sum.ll
	$(CC) main-sum.ll -o main-sum.exe

clean:
	rm -f *.ll *.png .*.dot *.exe *.out
