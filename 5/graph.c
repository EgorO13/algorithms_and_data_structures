#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <limits.h>
#include "queue.h"
#include "base.h"
#include "private_graph.h"
#include "graph.h"

int help_search(Graph *g, char* name) {
	int ans = -1;
	Vertex **v = g->vector;
	for (int i = 0; i < g->size; i++) {
		if (strcmp(name, (v[i])->name) == 0) return i;
	}
	return -1;
}

err graph_create(Graph **g) {
	Graph *new_g = calloc(1, sizeof(Graph));
	if (new_g == NULL) return ERR_MEM;
	Vertex **v = malloc(sizeof(Vertex));
	if (v == NULL) return ERR_MEM;
	new_g->vector = v;
	*g = new_g;
	return ERR_OK;
}

err graph_insert_vertex(Graph *g, char *name, int type) {
	if (g == NULL || name == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	if (help_search(g, name) > -1) return ERR_BAD;
	Vertex *n = malloc(sizeof(Vertex));
	if (n == NULL) return ERR_MEM;
	v = realloc(v, (g->size + 1) * sizeof(Vertex));
	if (v == NULL) {
		free(n);
		return ERR_MEM;
	}
	n->name = strdup(name);
	n->type = type;
	n->next = NULL;
	v[g->size++] = n;
	g->vector = v;
	return ERR_OK;	
}

err graph_insert_edge(Graph *g, char *name_o, char *name_i, int len) {
	if (g == NULL || name_i == NULL || name_o == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	int mark = help_search(g, name_i), index = help_search(g, name_o);
	if (mark == -1 || index == -1) return ERR_BAD;
	Edge *n = calloc(1, sizeof(Vertex));
	if (n == NULL) return ERR_MEM;
	n->len = len;
	n->name = strdup(name_i);
	n->next = (v[index])->next;
	(v[index])->next = n;
	g->vector = v;
	return ERR_OK;	
}

err graph_del_vertex(Graph *g, char *name) {
	if (g == NULL || name == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	int index = help_search(g, name);
	if (index < 0) return ERR_BAD;
	Vertex *n = v[index];
        Edge *now = n->next, *par;
	while (now != NULL) {
		par = now->next;
		free(now->name);
		free(now);
		now = par;
	}
	free(n->name);
	free(n);
	v[index] = v[--g->size];
	if (g->size != 0) {
		v = realloc(v, (g->size) * sizeof(Vertex));
		if (v == NULL) return ERR_MEM;
	}
	Vertex *now_v;
	for (int i = 0; i < g->size; i++) {
		now_v = v[i];
	       	now = now_v->next;
		par = now;
		while (now != NULL) {
			if (strcmp(name, now->name) == 0) {
				if (now_v->next == now) now_v->next = now->next;
				else par->next = now->next;
				free(now->name);
				free(now);
				break;		
			}
			par = now;
			now = now->next;
		}
	}
	g->vector = v;
	return ERR_OK;	
}

err graph_del_edge(Graph *g, char *name_o, char *name_i) {
	if (g == NULL || name_i == NULL || name_o == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	for (int i = 0; i < g->size; i++) {
		if (strcmp(name_o, (v[i])->name) == 0) {
			Vertex *now_v = v[i];
		      	Edge *now = now_v->next, *par;
			while (now != NULL) {
				if (strcmp(name_i, now->name) == 0) {
					if (now_v->next == now) now_v->next = now->next;
					else par->next = now->next;
					free(now->name);
					free(now);
					return ERR_OK;
				}
				par = now;
				now = now->next;
			}
			return ERR_BAD;
		}
	}
	return ERR_BAD;	
}

err graph_change_vertex(Graph *g, char *name, char *new_name, int new_type) {
	if (g == NULL || name == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	int index = help_search(g, name);
	if (index == -1) return ERR_BAD;
	free((v[index])->name);
	(v[index])->name = strdup(new_name);
	(v[index])->type = new_type;
	return ERR_OK;
}

err graph_change_edge(Graph *g, char *name_o, char *name_i, int new_len) {
	if (g == NULL || name_o == NULL || name_i == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	int index = help_search(g, name_o);
	if (index == -1) return ERR_BAD;
	Vertex *now_v = v[index];
        Edge *now = now_v->next, *par;
	while (now != NULL) {
		if (strcmp(name_i, now->name) == 0) {
			now->len = new_len;
			return ERR_OK;
		}
		par = now;
		now = now->next;
	}
	return ERR_BAD;
}

err graph_print(Graph *g) {
	if (g == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	for (int i = 0; i < g->size; i++) {
		Vertex *now_v = v[i];
	        Edge *now = now_v->next, *par;
		printf("%s {%d}: ", now_v->name, now_v->type);
		while (now != NULL) {
			printf("(%s; %d) ", now->name, now->len);
			par = now;
			now = now->next;
		}
		printf("\n");
	}
	return ERR_OK;
}

err graph_free(Graph *g) {
	if (g == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	for (int i = 0; i < g->size; i++) {
		Vertex *now_v = v[i];
		Edge *now = now_v->next, *par;
		while (now != NULL) {
			par = now;
			now = now->next;
			free(par->name);
			free(par);
		}
		free(now_v->name);
		free(now_v);
	}
	free(g->vector);
	free(g);
	return ERR_OK;	
}

err graph_print_graphviz(Graph *g, char *namef) {
	if (g == NULL || namef == NULL) return ERR_BAD;
	FILE *f = fopen(namef, "w");
	if (f == NULL) return ERR_FILE;
	fprintf(f, "digraph G {\n");
	fprintf(f, "  node [shape=box, style=rounded, fontname=\"Roboto\"];\n");
	Vertex **v = g->vector;
	for (int i = 0; i < g->size; i++) {
		Vertex *now_v = v[i];
	        Edge *now = now_v->next, *par;
		fprintf(f, " %s [label=\"%s (%d)\"];\n", now_v->name, now_v->name, now_v->type);
		while (now != NULL) {
			fprintf(f, " \"%s\" -> \"%s\" [label=\"%d\"];\n", now_v->name, now->name, now->len);
			par = now;
			now = now->next;
		}
	}
	if (g->size == 0) fprintf(f, " \"empty\" [label=\"Empty graph\"];\n");
	fprintf(f, "}\n");
	fclose(f);
	return ERR_OK;
}



err graph_bfs(Graph *g, char *name) {
	if (g == NULL || g->size == 0) return ERR_BAD; 
	Vertex **v = g->vector;
	int start_ind = help_search(g, name);
	if (start_ind == -1 || (v[start_ind])->type != 1) return ERR_BAD;
	int *visit = calloc(g->size, sizeof(int)), mark, now_ind = 0, ans = 0;
	if (visit == NULL) return ERR_MEM;
	Queue *q;
	mark = queue_create(&q);
	if (mark == ERR_MEM) {
		free(visit);
		return ERR_MEM;
	}
	visit[start_ind] = 1;
	queue_insert(q, start_ind);
	printf("BFS: ");
	while (queue_empty(q) == 0) {
		queue_del(q, &now_ind);
		Vertex *now = v[now_ind];
		printf("(%s; %d) ", now->name, now->type);
		if (now->type == 3) ans = 1;
		Edge *e = now->next;
		while (e != NULL) {
			int ind = help_search(g, e->name);
			if (visit[ind] == 0) {
				visit[ind] = 1;
				queue_insert(q, ind);
			}
			e = e->next;
		}
	}	
	queue_free(q);
	free(visit);
	if (ans) return ERR_YES;
	return ERR_NO;
}

err graph_sp(Graph *g, char *s_name, char *e_name, int **s_path, int *path_length, int *distance) {
	if (g == NULL || s_name == NULL || e_name == NULL) return ERR_BAD;
	Vertex **v = g->vector;
	int s_ind = help_search(g, s_name), e_ind = help_search(g, e_name);
	if (s_ind == -1 || e_ind == -1) return ERR_BAD;
	if (v[s_ind]->type != 1 || v[e_ind]->type != 3) return ERR_BAD;

	int size = g->size;
	int *dist = malloc(size * sizeof(int));
	if (dist == NULL) return ERR_MEM;
	int *visit = calloc(size, sizeof(int));
	if (visit == NULL) {
		free(dist);
		return ERR_MEM;
	}
	int *prev = malloc(size * sizeof(int));
	if (prev == NULL) {
		free(dist);
		free(visit);
		return ERR_MEM;
	}

	for (int i = 0; i < size; i++) {
		dist[i] = INT_MAX;
		prev[i] = -1;
	}
	dist[s_ind] = 0;
	for (int i = 0; i < size; i++) {
		int min_dist = INT_MAX, ind = -1;
		for (int j = 0; j < size; j++) {
			if (visit[j] == 0 && dist[j] < min_dist) {
				min_dist = dist[j];
				ind = j;
			}
		}
		if (ind == -1) break;
		visit[ind] = 1;
		Edge *e = v[ind]->next;
		while (e != NULL) {
			int v_ind = help_search(g, e->name);
			if (visit[v_ind] == 0 && dist[ind] != INT_MAX && dist[ind] + e->len < dist[v_ind]) {
				dist[v_ind] = dist[ind] + e->len;
				prev[v_ind] = ind;
			}
			e = e->next;
		}	
		printf("\n");
	}
	if (dist[e_ind] != INT_MAX) {
		int *path = malloc(size * sizeof(int)), now = e_ind, path_len = 0;
		if (path == NULL) {
			free(prev);
			free(dist);
			free(visit);
			return ERR_MEM;
		}
		while (now != -1) {
			path[path_len++] = now;
			now = prev[now];
		}
		*s_path = path;
		*path_length = path_len;
		*distance = dist[e_ind];
	}
	free(prev);
	free(visit);
	free(dist);
	return ERR_OK;
}

void base_floyd(Graph *g, int **dist) {
	int n = g->size;
	Vertex **v = g->vector;
	for (int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {
			if (i == j) dist[i][j] = 0;
			else dist[i][j] = INT_MAX;
		}
	}
	for(int i = 0; i < n; i++) {
		Edge *e = v[i]->next;
		while(e != NULL) {
			int j = help_search(g, e->name);
			dist[i][j] = e->len;
			e = e->next;
		}
	}
	for(int k = 0; k < n; k++) {
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < n; j++) {
				if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && dist[i][j] > dist[i][k] + dist[k][j]) {
					dist[i][j] = dist[i][k] + dist[k][j];
				}
			}
		}
	}
}

err graph_find_exit(Graph *g, char *s_name, char **find_name, int *len) {
	int s_ind = help_search(g, s_name);
	Vertex **v = g->vector;
	*len = INT_MAX;
	if (s_ind == -1 || v[s_ind]->type != 1) return ERR_BAD;
	int **dist = malloc(g->size * sizeof(int*));
	if (dist == NULL) return ERR_MEM;
	for (int i = 0; i < g->size; i++) {
		dist[i] = malloc(g->size * sizeof(int));
		if (dist[i] == NULL) {
			for (int j = 0; j < i; j++) free(dist[j]);
			free(dist);
		}
	}
	base_floyd(g, dist);
	for(int i = 0; i < g->size; i++) {
		if(v[i]->type == 3) {
			if(dist[s_ind][i] < *len) {
				*len = dist[s_ind][i];
				*find_name = v[i]->name;
			}
		}
	}
	for (int i = 0; i < g->size; i++) free(dist[i]);
	free(dist);
}

