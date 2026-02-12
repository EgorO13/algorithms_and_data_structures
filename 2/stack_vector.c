#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "h_files/stack.h"
#include "h_files/stack.h"
#include "h_files/task.h"
#include "h_files/private_vector.h"

err ovf(const Stack *s) {
	if (s->len == s->cap) {
		return ERR_BAD;
	}
	return ERR_OK;
}

err stack_push(Stack *s, char *symb) {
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

err stack_pop(Stack *s, char **symb) {
	char **vec = s->vector, l = s->len;
	if (l == 0) {
		return ERR_BAD;
	}
	s->len -= 1;
	*symb = vec[TOP(l)];
	return ERR_OK;
}

err stack_create(Stack **s, int mem) {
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

err stack_free(Stack *s) {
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

void stack_print(Stack *s) {
	int top = TOP(s->len);
	char **vec = s->vector;
	for (int i = top; i >= 0; i--) {
		printf("%s ", vec[i]);
	}
	printf("\n");
}

