#include <stdio.h>
#include <stdlib.h>
#include "base.h"
#include "tree_private.h"
#include "tree.h"
#include "stack.h"

err stack_create(Stack **s) {
	*s = calloc(1, sizeof(Stack));
	if (*s == NULL) return ERR_MEM;
	return ERR_OK;
}

err stack_push(Stack *s, Cell *c) {
	Elem *new = malloc(sizeof(Stack));
	if (new == NULL) return ERR_MEM;
	new->cell = c;
	new->before = s->top;
	s->top = new;
	s->size += 1;
	return ERR_OK;
}

Cell *stack_pop(Stack *s) {
	Elem *now = s->top;
	s->top = now->before;
	Cell *c = now->cell;
	free(now);
	s->size -= 1;
	return c;
}

void stack_free(Stack *s) {
	Elem *now = s->top, *del;
	while (now != NULL) {
		del = now;
		now = now->before;
		free(del->cell);
		free(del);
	}
	free(s);
}

void stack_print(Stack *s) {
	Elem *now = s->top;
	while (now != NULL) {
		printf("%s ", now->cell->node->key);
		now = now->before;
	}
	printf("\n");
}
