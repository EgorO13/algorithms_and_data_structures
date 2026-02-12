#ifndef STACK_H
#define STACK_H
#ifdef LIST_STRUCT
#include "private_list.h"
#else
#include "private_vector.h"
#endif
#include "func.h"
#define OPERATORS "-+/*"
#define OPERANDS "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM"
#define DELIM " \t"
#define TOP(len) len - 1

typedef struct Stack Stack;

err stack_create(Stack **s, int mem);
err stack_push(Stack *s, char *symb);
err stack_pop(Stack *s, char **symb);
err stack_free(Stack *s);
err task(Stack *s, Stack *i);

#endif
