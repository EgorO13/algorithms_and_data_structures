#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "base.h"
#include "tree_private.h"
#include "tree.h"
#include "read.h"
#include <readline/readline.h>

int main() {
	int n = 0, mark = 0, rel = 0, mark1 = 0, count;
	unsigned int k = 0;
	char *f;
	Tree *t = NULL;
	Location *l;
	f = readline("Input file name: ");
	mark1 = tree_create(&t);
	if (mark1 == ERR_MEM) return 0;
	while (f != NULL) {
		mark1 = hard_tree_read(t, f);
		free(f);
		if (mark1 == ERR_FILE) printf("Bad file, can't read\n");
		else if (mark1 == ERR_MEM) break;
		else {
			printf("Input search key: ");
			mark1 = input(&k, 0);
			if (mark1 == ERR_EOF) break;
			l = NULL;
			mark1 = hard_tree_search(t, k, &l);
			if (mark1 == ERR_BAD) printf("Can't search\n");
			int mark2 = 0;
			if (l != NULL) printf("Loc.: ");
       			while (l != NULL) {
				mark2 = 1;
				printf("%s:%d:%d ", l->file, l->x, l->y);
				l = l->next;
			}
			if (mark2) printf("\n");
			else if (mark1 == ERR_OK) printf("Bad rel, can't search\n");
		}
		hard_tree_free(t);
		mark1 = tree_create(&t);
		if (mark1 == ERR_MEM) return 0;
		f = readline("Input file name: ");
	}
	hard_tree_free(t);
	return 0;
}
