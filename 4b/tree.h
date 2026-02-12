#ifndef TREE_H
#define TREE_H
#include <stdio.h>
#include "base.h"
#include "tree_private.h"

typedef struct Info Info;
typedef struct Node Node;
typedef struct Tree Tree;

err tree_create(Tree **t);
err tree_insert(Tree *t, unsigned int key, char *info);
err tree_del(Tree *t, unsigned int key);
err tree_search(Tree *t, unsigned int key, int rel, Info **info);
err tree_search_delta(Tree *t, unsigned int key, int rel, Info **info);
err tree_free(Tree *t);
err tree_order(Tree *t);
err tree_print_like_tree(Tree *t);
err tree_print_graphviz(Tree *t, char *namef);
err tree_generate(Tree *t, size_t count);

err hard_tree_search(Tree *t, unsigned int key, Location **location);
err hard_tree_insert(Tree *t, unsigned int key, int x, int y, char *namef);
err hard_tree_print_like_tree(Tree *t); 
err hard_tree_free(Tree *t);
#endif
