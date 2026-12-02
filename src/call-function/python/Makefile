
PNGS := $(patsubst %.py,%.png,$(wildcard *.py))
LLS := $(patsubst %.py,%.ll,$(wildcard *.py))
EXES := $(patsubst %.py,%.exe,$(wildcard *.py))

#all : if-1.py
#	python if-1.py
#	opt -passes=dot-cfg -disable-output if-1.ll
#	dot -Tpng .main.dot -o if-1_cfg.png

PY = python
CC = clang
OPT=opt

all : lls pngs exes

lls: $(LLS)

pngs: $(PNGS)

exes: $(EXES)

%.png : %.ll
	$(OPT) -passes=dot-cfg -disable-output $^
	dot -Tpng .main.dot -o $^-main_cfg.png
	dot -Tpng .soma.dot -o $^-soma_cfg.png

%.ll : %.py
	$(PY) $^

%.exe : %.ll
	$(CC) $^ -o $@

clean:
	rm *.ll
	rm *.png
	rm .*.dot
	rm *.exe
