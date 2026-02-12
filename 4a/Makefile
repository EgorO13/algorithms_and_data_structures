CC=gcc
SOURCES=main.c read.c func.c stack.c
OBJECTS=$(SOURCES:.c=.o)
LEAK=--leak-check=full
LAB=lab4a
LD=LD_LIBRARY_PATH=.

FILE=tree.c	

default:
	$(CC) -fpic -c $(FILE) -o tree.o
	$(CC) -shared tree.o -o libtree.so
	$(CC) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o lab4a -L. -l:libtree.so -lreadline
start:
	$(LD) valgrind $(LEAK) ./lab4a
time:
	$(CC) -fpic -c $(FILE) -o tree.o
	$(CC) -shared tree.o -o libtree.so
	$(CC) -O3 -c read.c func.c time.c stack.c
	$(CC) read.o func.o time.o stack.o -g -o time4a -L. -l:libtree.so
	$(LD) ./time4a
clean:
	rm -f *.o lab4a time4a *.so 

.PHONY: clean start time
