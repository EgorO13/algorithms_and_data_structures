#include <stdlib.h>
#include <stdio.h>
#ifndef FUNC_H
#define FUNC_H

typedef enum {
	ERR_OK = 0,
	ERR_EOF = -1,
	ERR_MEM = 1,
	ERR_BAD = 1,
} err;

err input(int *n, int flag);
char *make_operand(char *o1, char *o2, char *oper);

#endif
