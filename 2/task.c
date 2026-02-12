#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "h_files/stack.h"
#include "h_files/func.h"
#ifdef LIST_STRUCT
#include "h_files/private_list.h"
#else
#include "h_files/private_vector.h"
#endif

err task(Stack *s, Stack *i) {
	int lengh = s->len, mark = 0;
	char *o1 = NULL, *o2 = NULL, *new_op = NULL, *oper;
	for (int j = 0; j < lengh; j++) {
		stack_pop(s, &oper);
		if (strchr(OPERANDS, *oper) != NULL) {
			mark = stack_push(i, oper);
			free(oper);
			if (mark) return ERR_BAD;
		}
		else {
			if (i->len < 2) {
				printf("Bad input\n");
				free(oper);
				return ERR_OK;
			}
			mark = stack_pop(i, &o1);
			if (mark) return ERR_BAD;
			mark = stack_pop(i, &o2);
			if (mark) return ERR_BAD;
			new_op = make_operand(o1, o2, oper);
			mark = stack_push(i, new_op);
			if (mark) return ERR_BAD;
			free(new_op);
		}
	}	
	if (i->len != 1) {
		printf("Bad input\n");
		return ERR_OK;
	}
	#ifdef LIST_STRUCT
		printf("%s\n", (i->start)->formula);
	#else
		printf("%s\n", (i->vector)[TOP(i->len)]);
	#endif
	return ERR_OK;
}

err stack_input(Stack *s) {
	printf("> ");
	char ch = getchar(), *f;
	int mark = 0;
	while (ch != '\n') {
		if (ch == EOF) {
			printf("EOF\n");
			return ERR_EOF;
		}
		if (strchr(OPERANDS, ch) != NULL || strchr(OPERATORS, ch) != NULL) {
			f = malloc(2 * sizeof(char));
			if (f == NULL) return ERR_MEM;
			f[0] = ch;
			f[1] = '\0';
			mark = stack_push(s, f); 
			if (mark == ERR_BAD) {
				scanf("%*[^\n]");
				free(f);
				return ERR_OK;
			}
			else if (mark == ERR_MEM) {
				printf("ERR_MEM\n");
				free(f);
				return ERR_MEM;
			}
			free(f);
		}
		ch = getchar();
	}
	return ERR_OK;
}


