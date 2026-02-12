#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "head.h"
#include "func.h"
#include "task.h"

err ovf(const Stack *s) {
	if (s->len == s->cap) {
		return ERR_BAD;
	}
	return ERR_OK;
}

err in_stack(Stack *s, char *symb) {
	char **vec = s->vector;
	if (ovf(s) == 1) {
		printf("OVF, i reed only first %d symbols\n", s->cap);
		return ERR_BAD;
	}
	char *nsymb = strdup(symb);
	if (nsymb == NULL) {
		return ERR_MEM;
	}
	vec[s->len] = nsymb;
	s->len += 1;
	return ERR_OK;
}

err out_stack(Stack *s, char **symb) {
	char **vec = s->vector, l = s->len;
	if (l == 0) {
		return ERR_BAD;
	}
	s->len -= 1;
	*symb = vec[TOP(l)];
	return ERR_OK;
}

err create_stack(Stack **s, int mem) {
	int n = mem;	
	(*s) = malloc(1 * sizeof(Stack));
	if ((*s) == NULL) {
		return ERR_MEM;
	}
	char **vector = malloc(n * sizeof(char*));
	if (vector == NULL) {
		return ERR_MEM;
	}
	(*s)->cap = n;
        (*s)->len = 0;
        (*s)->vector = vector;
	return ERR_OK;
}

err free_stack(Stack *s) {
	int l = s->len;
	char **vec = s->vector;
	for (int i = 0; i < l; i++) {
		if (vec[i] != NULL) {
			free(vec[i]);
		}
	}
	free(vec);
	free(s);
	return ERR_OK;
}

void print_stack(Stack *s) {
	int top = TOP(s->len);
	char **vec = s->vector;
	for (int i = top; i >= 0; i--) {
		printf("%s ", vec[i]);
	}
	printf("\n");
}

