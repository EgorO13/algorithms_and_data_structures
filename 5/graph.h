#ifndef GRAPH_H
#define GRAPH_H
#include "base.h"
#include "private_graph.h"

typedef struct Edge Edge;
typedef struct Vertex Vertex;
typedef struct Graph Graph;

err graph_create(Graph **g); 
err graph_insert_vertex(Graph *g, char *name, int type);
err graph_insert_edge(Graph *g, char *name_o, char *name_i, int len);
err graph_del_vertex(Graph *g, char *name);
err graph_del_edge(Graph *g, char *name_o, char *name_i);
err graph_change_vertex(Graph *g, char *name, char *new_name, int new_type);
err graph_change_edge(Graph *g, char *name_o, char *name_i, int new_len);
err graph_print(Graph *g);
err graph_print_graphviz(Graph *g, char *namef);
err graph_free(Graph *g);

err graph_bfs(Graph *g, char *name); 
err graph_sp(Graph *g, char *s_name, char *e_name, int **s_path, int *path_length, int *distance);
err graph_find_exit(Graph *g, char *s_name, char **find_name, int *len); 
#endif
