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
	unsigned int info;
	Info *i;
	char *f, *k;
	Tree *t = NULL;
	printf("------------Menu------------\n1 - input from file\n2 - generate\n3 - search with key\n4 - search max\n5 - insert\n6 - del\n7 - print round\n8 - print like tree\n9 - print better\nelse - end\n----------------------------\n");
	mark1 = tree_create(&t);
	if (mark1 == ERR_MEM) return 0;
	printf("> ");
	mark = input(&n, 1);
	while (mark == ERR_OK) {
		if (n == 1) {
			if (t != NULL) {
				tree_free(t);
				printf("Free last tree\n");
			}
			f = readline("Input file name: ");
			if (f == NULL) break;
			mark1 = tree_create(&t);
			if (mark1 == ERR_MEM) return 0;
			mark1 = tree_read(t, f);
			free(f);
			if (mark1 == ERR_FILE) printf("Bad file, can't read\n");
		}
		else if (n == 2) {
			if (t != NULL) {
				tree_free(t);
				printf("Free last tree\n");
			}
			printf("Input count: ");
			mark1 = input(&count, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_create(&t);
			if (mark1 == ERR_MEM) return 0;
			mark1 = tree_generate(t, count);
			if (mark1 == ERR_MEM) return 0;
		}
		else if (n == 3) {
			k = readline("Input search key: ");
			if (k == NULL) break;
			printf("Input rel (0 for all): ");
			mark1 = input(&rel, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_search(t, k, rel, &i);
			if (mark1 == ERR_BAD) printf("Can't search\n");
			else if (rel == 0) {
				printf("Info: ");
       				while (i != NULL) {
					printf("%d ", i->info);
					i = i->before;
				}
				printf("\n");
			}
			else printf("Info: %d\n", i->info);
			free(k);
		}
		else if (n == 4) {
			printf("Input rel (0 for all): ");
			mark1 = input(&rel, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_search_max(t, rel, &i);
			if (mark1 == ERR_BAD) printf("Can't search\n");
			else if (rel == 0) {
				printf("Info: ");
       				while (i != NULL) {
					printf("%d ", i->info);
					i = i->before;
				}
				printf("\n");
			}
			else printf("Info: %d\n", i->info);
		}
		else if (n == 5) {
			k = readline("Input insert key: ");
			if (k == NULL) break;
			printf("Input info: ");
			mark1 = input(&info, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_insert(t, k, info);
			if (mark1 == ERR_BAD) printf("Can't insert\n");
			free(k);
		}
		else if (n == 6) {
			k = readline("Input del key: ");
			if (k == NULL) break;
			printf("Input rel: ");
			mark1 = input(&rel, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_del(t, k, rel);
			if (mark1 == ERR_BAD) printf("Can't del\n");
			free(k);
		}
		else if (n == 7) {
			mark1 = tree_print_round(t);
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			if (mark1 == ERR_MEM) return 0;
		}
		else if (n == 8) {
			mark1 = tree_print_like_tree(t);
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			if (mark1 == ERR_MEM) return 0;
		}
		else if (n == 9) {
			f = readline("Input file name: ");
			if (f == NULL) break;
			mark1 ==tree_print_graphviz(t, f); 
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			else if (mark1 == ERR_FILE) printf("Bad file, can't print\n");
			else printf("Don't forgot 'dot -Tpng %s -o pic_name'\n", f);
			free(f);
		}
		else {
			printf("End\n");
			break;
		}
		printf("> ");
		mark = input(&n, 1);
	}
	mark1 = ERR_OK;
	if (t != NULL) mark1 = tree_free(t);
	if (mark1 == ERR_MEM) return 0;
	return 0;
}

