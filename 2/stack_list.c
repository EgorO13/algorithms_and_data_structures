#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "h_files/func.h"
#include "h_files/stack.h"
#include "h_files/task.h"
#include "h_files/private_list.h"

void stack_print(Stack *s) {
	if (s->start == NULL) return;
	Symbol *symb = s->start;
	int length = s->len;
	for (int i = 0; i < length; i++) {
		printf("%s", symb->formula);
		symb = symb->next;
	}
	printf("\n");
}

err stack_push(Stack *s, char *form) {
	Symbol *new = malloc(1 * sizeof(Symbol));
	if (new == NULL) return ERR_MEM;
	char* nform = strdup(form);
	if (nform == NULL) return ERR_MEM;
	new->formula = nform;
	new->next = s->start;
	s->start = new;
	s->len += 1;
	return ERR_OK;
}

err stack_pop(Stack *s, char **symb) {
	Symbol *now = s->start;
	if (now == NULL) return ERR_BAD;
	*symb = now->formula;
	s->start = now->next;	
	s->len -= 1;
	free(now);
	return ERR_OK;
}

err stack_create(Stack **s, int mem) {
	*s = malloc(1 * sizeof(Stack));
	if (*s == NULL) return ERR_MEM;	
	(*s)->len = 0;
	(*s)->start = NULL;
	return ERR_OK;
}

err stack_free(Stack *s) {
	Symbol *symb = s->start, *next;
	while (symb != NULL) {
		next = symb->next;
		if (symb->formula != NULL) {
			free(symb->formula);
		}
		free(symb);
		symb = next;
	}
	free(s);
	return ERR_OK;
}
