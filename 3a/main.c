#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include "table.h"
#include "read.h"
#include "base.h"
#include "сase.h"

int main() {
	int n = 0, mark = 0, rel = 0, mark1 = 0;
	char *f, *s, *d;
	Table *t = NULL;
	printf("---------Menu---------\n1 - input from file\n2 - input from cansole\n3 - serch\n4 - del\n5 - add\n6 - print\nelse - end\n----------------------\n");
	printf("> ");
	mark = scanf("%d", &n);
	create(&t);
	while (mark == 1) {
		if (n == 1) {
			mark1 = case_readf(&t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				freet(t);
				return 0;
			}
		}
		else if (n == 2) {
			mark1 = case_readc(&t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				freet(t);
				return 0;
			}

		}
		else if (n == 3) {
			mark1 = case_search(t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				freet(t);
				return 0;
			}
		}
		else if (n == 4) {
			mark1 = case_del(t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				freet(t);
				return 0;
			}
		}
		else if (n == 5) {
			mark1 = case_add(t);
		}
		else if (n == 6) {
			print(t);
		}
		else {
			freet(t);
			return 0;
		}
		printf("> ");
		mark = scanf("%d", &n);
	}
	freet(t);
	return 0;
}
