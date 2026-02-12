#ifndef READ_H
#define READ_H
#include <stdio.h>
#include "base.h"
#include "tree_private.h"
#include "tree.h"

err tree_read(Tree *t, char *namef);
err input(int *n, int flag);
err hard_tree_read(Tree *t, char *namef);

#endif
