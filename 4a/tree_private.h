#ifndef PRIVATE_H
#define PRIVATE_H
#include <stdio.h>

typedef struct Info {
	unsigned int info;
	int rel;
	struct Info *before;
} Info;

typedef struct Node {
	char *key;
	Info *info;
	struct Node *left;
	struct Node *right;
} Node;

typedef struct Tree {
	Node *root;
	size_t height;
} Tree;

#endif
