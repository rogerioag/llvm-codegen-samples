PNGS := $(patsubst %.py,%.png,$(wildcard *.py))
LLS := $(patsubst %.py,%.ll,$(wildcard *.py))
EXES := $(patsubst %.py,%.exe,$(wildcard *.py))

PY = python
CC = clang
OPT = opt

all : lls pngs exes

lls: $(LLS)

pngs: $(PNGS)

exes: $(EXES)

%.png : %.ll
	$(OPT) -passes=dot-cfg -disable-output $^
	dot -Tpng .main.dot -o $^.png

%.ll : %.py
	$(PY) $^
	mv meu_modulo.ll $@

%.exe : %.ll
	$(CC) $^ -o $@

clean:
	rm -f *.ll *.png .*.dot *.exe
