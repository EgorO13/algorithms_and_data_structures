#ifndef PRIVATE_H
#define PRIVATE_H
#include <stdio.h>

typedef struct Location {
	char *file;
	int x;
	int y;
	struct Location *next;
} Location;

typedef struct Info {
	char *info;
	int rel;
	struct Info *before;
} Info;

typedef struct Node {
	unsigned int key;
	Location *location;
	Info *info;
	struct Node *parent;
	struct Node *left;
	struct Node *right;
	size_t size;
} Node;

typedef struct Tree {
	Node *root;
} Tree;

#endif
