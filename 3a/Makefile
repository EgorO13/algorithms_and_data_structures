CC=gcc
SOURCES=main.c case.c table.c read.c
OBJECTS=$(SOURCES:.c=.o)
LEAK=--leak-check=full
LAB=lab3a
LD=LD_LIBRARY_PATH=.

FILE=table.c	

default:
	$(CC) -fpic -c $(FILE) -o table.o
	$(CC) -shared table.o -o lib.so
	$(CC) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o lab3a -L. -l:lib.so -lreadline
start:
	$(LD) valgrind $(LEAK) ./lab3a

clean:
	rm -f *.o lab3a *.so

.PHONY: clean start


