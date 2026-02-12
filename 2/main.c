#include <stdlib.h>
#include <stdio.h>
#include "h_files/stack.h"
#include "h_files/task.h"

int main() {
	int mark = 0, mark_c = 0, mark_i = 0, mark_t = 0, n = 0;
	Stack *s, *i;
	while (mark == 0) {
		#ifndef LIST_STRUCT
		printf("Input mem: ");
		mark_i = input(&n, 1);
		if (mark_i == -1) {
			return 0;
		}
		#endif
		mark_c = stack_create(&s, n);
		if (mark_c != ERR_OK) {
			break;
		}
		mark_c = stack_create(&i, n);
		if (mark_c != ERR_OK) {
			stack_free(s);
			break;
		}
		mark = stack_input(s);
		if (mark == ERR_OK) {
			mark_t = task(s, i);
			if (mark_t != ERR_OK) {
				stack_free(s);
				stack_free(i);
				printf("Error in task(s, i)\n");
				return 0;
			}
		}
		else {
			stack_free(s);
			stack_free(i);
			return 0;
		}
		stack_free(s);
	       	stack_free(i);
	}
	return 0;
}


