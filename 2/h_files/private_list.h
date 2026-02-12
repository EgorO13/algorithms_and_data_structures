#ifndef LPRIVATE_H
#define LPRIVATE_H
#include<stdio.h>

typedef struct Symbol {
	char *formula;
	struct Symbol *next;
} Symbol;

typedef struct Stack {
	int len;
	Symbol *start;
} Stack;

#endif
