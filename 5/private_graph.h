#ifndef PRIVATE_H
#define PRIVATE_H

typedef struct Edge {
	char *name;
	int len;
	struct Edge *next;
} Edge;

typedef struct Vertex {
	char *name;
	int type; // 1 - вход, 2 - переход, 3 - выход
	Edge *next;
} Vertex;

typedef struct Graph {
	int size;
	Vertex **vector;
} Graph;

#endif
