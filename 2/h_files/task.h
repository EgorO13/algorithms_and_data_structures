#ifndef TASK_H
#define TASK_H
#include <stdlib.h>
#include <stdio.h>
#include "stack.h"
#ifdef LIST_STRUCT
#include "private_list.h"
#else
#include "private_vector.h"
#endif


err task(Stack *s, Stack *i);
err stack_input(Stack *s);

#endif
