#ifndef TREE_H
#define TREE_H
#include <stdio.h>
#include "base.h"
#include "tree_private.h"

typedef struct Info Info;
typedef struct Node Node;
typedef struct Tree Tree;

err tree_create(Tree **t);
err tree_insert(Tree *t, char *key, unsigned int info);
err tree_del(Tree *t, char *key, int rel);
err tree_search(Tree *t, char *key, int rel, Info **info);
err tree_search_max(Tree *t, int rel, Info **info);
err tree_free(Tree *t);
err tree_print_round(Tree *t);
err tree_print_like_tree(Tree *t);
err tree_print_graphviz(Tree *t, char *namef);
err tree_generate(Tree *t, size_t count);

#endif
