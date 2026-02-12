#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "base.h"
#include "private_graph.h"
#include "graph.h"
#include "read.h"
#include <readline/readline.h>

int main() {
	int n = 0, mark = 0, mark1 = 0;
	int l = 0, t = 0;
	char *i, *i_i, *i_o;
	Graph *g = NULL;
	printf("-----------Menu-----------\n1 - insert vertex\n2 - insert edge\n3 - del vertex\n4 - del edge\n5 - change vertex data\n6 - change edge data\n7 - print\n8 - print graphviz\n9 - bfs\n10 - shortest puth\nelse - end\n--------------------------\n");
	mark1 = graph_create(&g);
	if (mark1 == ERR_MEM) return 0;
	printf("> ");
	mark = input(&n, 1);
	while (mark == ERR_OK) {
		if (n == 1) {
			i = readline("Input vertex name: ");
			if (i == NULL) break;
			printf("Input type (1 - entrance, 2 - transition, 3 - exit): ");
			mark1 = input(&t, 2);
			if (mark1 == ERR_EOF) {
				free(i);
				break;
			}
			mark1 = graph_insert_vertex(g, i, t);
			free(i);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't insert vertex\n");		
		}	
		else if (n == 2) {
			i_o = readline("Input 'out vertex' name: ");
			if (i_o == NULL) break;
			i_i = readline("Input 'in vertex' name: ");
			if (i_i == NULL) {
				free(i_o);
				break;
			}	
			printf("Input len: ");
			mark1 = input(&l, 0);
			if (mark1 == ERR_EOF) {
				free(i_i);
				free(i_o);
				break;
			}
			mark1 = graph_insert_edge(g, i_o, i_i, l);
			free(i_i);
			free(i_o);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't insert edge\n");		
		}	
		else if (n == 3) {
			i = readline("Input vertex name: ");
			if (i == NULL) break;
			mark1 = graph_del_vertex(g, i);
			free(i);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't del vertex\n");		
		}	
		else if (n == 4) {
			i_o = readline("Input 'out vertex' name: ");
			if (i_o == NULL) break;
			i_i = readline("Input 'in vertex' name: ");
			if (i_i == NULL) {
				free(i_o);
				break;
			}	
			if (mark1 == ERR_EOF) break;
			mark1 = graph_del_edge(g, i_o, i_i);
			free(i_i);
			free(i_o);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't del edge\n");		
		}
		else if (n == 5) {
			i = readline("Input vertex name: ");
			if (i == NULL) break;	
			i_i = readline("Input vertex new name: ");
			if (i_i == NULL) {
				free(i);
				break;
			}
			printf("Input new type (1 - entrance, 2 - transition, 3 - exit): ");
			mark1 = input(&t, 2);
			if (mark1 == ERR_EOF) {
				free(i);
				free(i_i);
				break;
			}
			mark1 = graph_change_vertex(g, i, i_i, t);
			free(i);
			free(i_i);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't change vertex\n");		
		}	
		else if (n == 6) {
			i_o = readline("Input 'out vertex' name: ");
			if (i_o == NULL) break;	
			i_i = readline("Input 'in vertex' name: ");
			if (i_i == NULL) {
				free(i_o);
				break;
			}
			printf("Input new len: ");
			mark1 = input(&l, 0);
			if (mark1 == ERR_EOF) {
				free(i_o);
				free(i_i);
				break;
			}
			mark1 = graph_change_edge(g, i_o, i_i, l);
			free(i_o);
			free(i_i);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't change edge\n");		
		}	
		else if (n == 7) graph_print(g);
		else if (n == 8) {
			i = readline("Input file name: ");
			if (i == NULL) break;
			mark1 == graph_print_graphviz(g, i); 
			if (mark1 == ERR_BAD) printf("Not graph, can't print\n");
			else if (mark1 == ERR_FILE) printf("Bad file, can't print\n");
			else printf("Don't forget 'dot -Tpng %s -o pic_name'\n", i);
			free(i);
		}
		else if (n == 9) {
			i = readline("Input vertex name: ");
			if (i == NULL) break;
			mark1 = graph_bfs(g, i);
			free(i);
			if (mark1 == ERR_BAD) printf("Can't do bfs\n");
			else if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_NO) printf("No way out\n");
			else printf("There is a way out\n");
		}
		else if (n == 10) {
			i_o = readline("Input 'out vertex' name: ");
			if (i_o == NULL) break;	
			i_i = readline("Input 'in vertex' name: ");
			if (i_i == NULL) {
				free(i_o);
				break;
			}
			int *path, len, count;
			mark1 = graph_sp(g, i_o, i_i, &path, &count, &len);
			free(i_i);
			free(i_o);
			if (mark1 == ERR_MEM) break;
			else if (mark1 == ERR_BAD) printf("Can't do sp\n");
			else {
				for (int i = count - 1; i >= 0; i--) printf("(%s) ", ((g->vector)[path[i]])->name);
				printf("\nvertex count = %d\nlen = %d\n", count, len);
				free(path);
			}

		}
		else if (n == 11) {
			i = readline("Input vertex name: ");
			if (i == NULL) break;
			char *find_name = NULL;
			int len = 0;
			graph_find_exit(g, i, &find_name, &len); 		
			free(i);
			if (mark1 == ERR_BAD) printf("Can't find\n");
			else if (mark1 == ERR_MEM) break;
			else if (find_name != NULL) printf("Name: %s\nLen: %d\n", find_name, len);
			else printf("Not found\n");
		}
		else {
			printf("End\n");
			break;
		}
		printf("> ");
		mark = input(&n, 1);
	}
	mark1 = ERR_OK;
	if (g != NULL) mark1 = graph_free(g);
	if (mark1 == ERR_MEM) return 0;
	return 0;
}
