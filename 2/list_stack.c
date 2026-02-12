#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "func.h"
#include "head.h"
#include "task.h"

void print_stack(Stack *s) {
	if (s->start == NULL) return;
	Symbol *symb = s->start;
	int length = s->len;
	for (int i = 0; i < length; i++) {
		printf("%s", symb->formula);
		symb = symb->next;
	}
	printf("\n");
}

err in_stack(Stack *s, char *form) {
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

err out_stack(Stack *s, char **symb) {
	Symbol *now = s->start;
	if (now != NULL) {
		*symb = now->formula;
		s->start = now->next;	
		s->len -= 1;
		free(now);
	}
	return ERR_OK;
}
err create_stack(Stack **s, int mem) {
	*s = malloc(1 * sizeof(Stack));
	if (*s == NULL) return ERR_MEM;	
	(*s)->len = 0;
	(*s)->start = NULL;
	return ERR_OK;
}

err free_stack(Stack *s) {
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
