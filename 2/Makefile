CC=gcc
SOURCES=main.c func.c task.c
OBJECTS=$(SOURCES:.c=.o)
LEAK=--leak-check=full
LD=LD_LIBRARY_PATH=.

ifeq ($(TYPE), ls)
	USE=-DLIST_STRUCT=1
        FILE=stack_list.c
	OFILE=stack_list_s.o	
	LIB=-l:s_lib.a 
	LAB=lab2_list
else ifeq ($(TYPE), ld)
	USE=-DLIST_STRUCT=1 
	FILE=stack_list.c
	OFILE=stack_list_d.o	
	LIB=-l:d_lib.so 
	LAB=lab2_list


else ifeq ($(TYPE), vs)
	FILE=stack_vector.c
	OFILE=stack_vector_s.o
	LIB=-l:s_lib.a
	LAB=lab2_vector
else ifeq ($(TYPE), vd)
	FILE=stack_vector.c
	OFILE=stack_vector_d.o
	LIB=-l:d_lib.so 
	LAB=lab2_vector
endif

slib:
	$(CC) -c $(USE) $(FILE) -o $(OFILE)
	ar rcs s_lib.a $(OFILE)
	$(CC) $(USE) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o $(LAB) -L. $(LIB)

dlib:
	$(CC) $(USE)  -fpic -c $(FILE) -o $(OFILE)
	$(CC) -shared $(OFILE) -o d_lib.so
	$(CC) $(USE) -g -c $(SOURCES)
	$(CC) $(OBJECTS) -g -o $(LAB) -L. $(LIB)

startl:
	$(LD) valgrind $(LEAK) ./lab2_list
startv:
	$(LD) valgrind $(LEAK) ./lab2_vector
clean:
	rm -f *.o lab2_* *.a *.so

.PHONY: clean slib dlib 


