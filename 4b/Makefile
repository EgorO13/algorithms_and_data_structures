CC=gcc
SOURCES=main.c read.c func.c
OBJECTS=$(SOURCES:.c=.o)
LEAK=--leak-check=full
LAB=lab4b
LD=LD_LIBRARY_PATH=.

FILE=tree.c	

default:
	$(CC) -fpic -c $(FILE) -o tree.o
	$(CC) -shared tree.o -o libtree.so
	$(CC) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o $(LAB) -L. -l:libtree.so -lreadline
start:
	$(LD) valgrind $(LEAK) ./lab4b
time:
	$(CC) -fpic -c $(FILE) -o tree.o
	$(CC) -shared tree.o -o libtree.so
	$(CC) -O3 -c read.c func.c time_main.c
	$(CC) read.o func.o time_main.o -g -o time4b -L. -l:libtree.so
	$(LD) ./time4b
hard:	
	$(CC) -fpic -c $(FILE) -o tree.o
	$(CC) -shared tree.o -o libtree.so
	$(CC) -O3 -c read.c hard_main.c func.c
	$(CC) read.o hard_main.o func.o -g -o hard4b -L. -l:libtree.so -lreadline
	$(LD) valgrind $(LEAK) ./hard4b

clean:
	rm -f *.o lab4b time4b hard4b *.so pic*

.PHONY: clean time start hard
