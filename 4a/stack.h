#ifndef STRUCT_H
#define STRUCT_H
#include <stdio.h>
#include "base.h"
#include "tree_private.h"

typedef struct Cell {
	Node *node;
	int level;
	int last;
	int right;
} Cell;

typedef struct Elem {
	struct Elem *before;
	Cell *cell;
} Elem;

typedef struct Stack {
	Elem *top;
	int size;
} Stack;

err stack_create(Stack **s);
void stack_free(Stack *s);
void stack_print(Stack *s);
err stack_push(Stack *s, Cell *c);
Cell *stack_pop(Stack *s);

#endif
