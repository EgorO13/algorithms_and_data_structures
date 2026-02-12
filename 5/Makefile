CC=gcc
SOURCES=main.c read.c queue.c
OBJECTS=$(SOURCES:.c=.o)
LEAK=--leak-check=full
LAB=lab5
LD=LD_LIBRARY_PATH=.

FILE=graph.c	

default:
	$(CC) -fpic -c $(FILE) -o graph.o
	$(CC) -shared graph.o -o libgraph.so
	$(CC) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o $(LAB) -L. -l:libgraph.so -lreadline
start:
	$(LD) valgrind $(LEAK) ./lab5
clean:
	rm -f *.o lab5 *.so pic*

.PHONY: clean start
