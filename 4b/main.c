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
	Info *info;
	char *f, *i, *str_info;
	Tree *t = NULL;
	printf("------------Menu------------\n1 - input from file\n2 - generate\n3 - search with key\n4 - search max delta\n5 - insert\n6 - del\n7 - print order\n8 - print like tree\n9 - print better\nelse - end\n----------------------------\n");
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
			else if (mark1 == ERR_MEM) break;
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
			printf("Input search key: ");
			mark1 = input(&k, 0);
			if (mark1 == ERR_EOF) break;
			printf("Input rel (0 for all): ");
			mark1 = input(&rel, 0);
			if (mark1 == ERR_EOF) break;
			info = NULL;
			mark1 = tree_search(t, k, rel, &info);
			if (mark1 == ERR_BAD) printf("Can't search\n");
			int mark2 = 0;
			if (info != NULL) printf("Info: ");
       			while (info != NULL) {
				if ((rel == 0 || rel == info->rel) && mark1 == ERR_OK) {
					mark2 = 1;
					printf("%s ", info->info);
					if (rel == info->rel) break;
				}
				info = info->before;
			}
			if (mark2) printf("\n");
			else if (mark1 == ERR_OK) printf("Bad rel, can't search\n");
		}
		else if (n == 4) {
			printf("Input key: ");
			mark1 = input(&k, 0);
			if (mark1 == ERR_EOF) break;
			printf("Input rel (0 for all): ");
			mark1 = input(&rel, 0);
			if (mark1 == ERR_EOF) break;
			info = NULL;
			mark1 = tree_search_delta(t, k, rel, &info);
			if (mark1 == ERR_BAD) printf("Can't search\n");
			int mark2 = 0;
			if (info != NULL) printf("Info: ");
       			while (info != NULL) {
				if ((rel == 0 || rel == info->rel) && mark1 == ERR_OK) {
					mark2 = 1;
					printf("%s ", info->info);
					if (rel == info->rel) break;
				}
				info = info->before;
			}
			if (mark2) printf("\n");
			else if (mark1 == ERR_OK) printf("Bad rel, can't search\n");
		}
		else if (n == 5) {
			printf("Input insert key: ");
			mark1 = input(&k, 0);
			if (mark1 == ERR_EOF) break;
			i = readline("Input insert info: ");
			if (i == NULL) break;
			mark1 = tree_insert(t, k, i);
			if (mark1 == ERR_BAD) printf("Can't insert\n");
			else if (mark1 == ERR_MEM) break;
			free(i);
		}
		else if (n == 6) {
			printf("Input del key: ");
			mark1 = input(&k, 0);
			if (mark1 == ERR_EOF) break;
			mark1 = tree_del(t, k);
			if (mark1 == ERR_BAD) printf("Can't del\n");
			else if (mark1 == ERR_MEM) break;
		}
		else if (n == 7) {
			mark1 = tree_order(t);
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			else if (mark1 == ERR_MEM) break;
		}
		else if (n == 8) {
			mark1 = tree_print_like_tree(t);
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			else if (mark1 == ERR_MEM) break;
		}
		else if (n == 9) {
			f = readline("Input file name: ");
			if (f == NULL) break;
			mark1 ==tree_print_graphviz(t, f); 
			if (mark1 == ERR_BAD) printf("Not tree, can't print\n");
			else if (mark1 == ERR_FILE) printf("Bad file, can't print\n");
			else printf("Don't forget 'dot -Tpng %s -o pic_name'\n", f);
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
