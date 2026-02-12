#ifndef HEAD_H
#define HEAD_H
#include "func.h"
#define OPERATORS "-+/*"
#define OPERANDS "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM"
#define DELIM " \t"
#define TOP(len) len - 1

#ifdef LIST_STRUCT
typedef struct Symbol {
	char *formula;
	struct Symbol *next;
} Symbol;

typedef struct Stack {
	int len;
	Symbol *start;
} Stack;
#else
typedef struct Stack {
	int cap;
	int len;
	char **vector;
} Stack;
#endif

err create_stack(Stack **s, int mem);
err in_stack(Stack *s, char *symb);
err out_stack(Stack *s, char **symb);
err free_stack(Stack *s);
err task(Stack *s, Stack *i);

#endif
