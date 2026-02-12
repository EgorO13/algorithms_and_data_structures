#include <stdio.h>
#include <stdlib.h>
#include "table.h"
#include "base.h"
#include "case.h"
#include "read.h"
#include <readline/readline.h>
#include "private_table.h"

int main() {
	int n = 0, mark = 0, rel = 0, mark1 = 0;
	char *f, *s, *d;
	Table *t = NULL;
	printf("---------Menu---------\n1 - input from file\n2 - input from console\n3 - search\n4 - del\n5 - add\n6 - print in console\n7 - print in file\nelse - end\n----------------------\n");
	printf("> ");
	mark = input(&n, 1);
	while (mark == ERR_OK) {
		if (n == 1) {
			char *f = readline("Input file: ");
			if (f == NULL) {
				printf("EOF\n");
				table_free(t);
				return 0;
			}
			if (t != NULL) {
				printf("Free last table\n");
				table_free(t);
			}
			mark1 = bin_read(&t, f);
			if (mark1 == ERR_FILE) {
				printf("Bad file\n");
			}
			else if (mark1 == ERR_BAD) {
				printf("Bad create\n");
				free(f);
				return 0;
			}
			free(f);
		}
		else if (n == 2) {
			if (t != NULL) {
				printf("Free last table\n");
				table_free(t);
			}
			mark1 = table_input(&t);
			if (mark1 == ERR_EOF) {
				table_free(t);
				return 0;
			}

		}
		else if (n == 3) {
			mark1 = case_search(t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				table_free(t);
				return 0;
			}
		}
		else if (n == 4) {
			mark1 = case_del(t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				table_free(t);
				return 0;
			}
		}
		else if (n == 5) {
			mark1 = case_insert(t);
			if (mark1 == ERR_EOF) {
				printf("EOF\n");
				table_free(t);
				return 0;

			}
		}
		else if (n == 6) table_print(t);
		else if (n == 7) {
			char *file = readline("Input file: ");
			if (file == NULL) {
				printf("EOF\n");
				table_free(t);
				return 0;
			}
			if (t == NULL) printf("No table\n");	
			else mark1 = bin_write(t, file);
			if (mark1 == ERR_BAD) {
				printf("Bad file\n");
			}
			free(file);
		}
		else {
			table_free(t);
			return 0;
		}
		printf("> ");
		mark = input(&n, 1);
	}
	if (t != NULL) table_free(t);
	return 0;
}
