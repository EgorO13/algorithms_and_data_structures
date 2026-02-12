#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "base.h"
#include "tree_private.h"
#include "tree.h"
#include "func.h"
#include "stack.h"

Node *help_search(Node *root, char *key, Node **child) {
	Node *baby = root, *parent = NULL;
	while (baby != NULL) {
		int mark = strcmp(baby->key, key);
		if (mark == 0) {
			*child = baby;
			return parent;
		}
		parent = baby;
		if (mark < 0) baby = baby->right;
		else baby = baby->left;
	}
	*child = NULL;
	return parent;
}

err tree_create(Tree **t) {
	*t = calloc(1, sizeof(Tree));
	if (*t == NULL) return ERR_MEM;
	return ERR_OK;
}

err tree_insert(Tree *t, char *key, unsigned int info) {
	if (t == NULL) return ERR_BAD;
	Info *i = malloc(1 * sizeof(Info));
	if (i == NULL) return ERR_MEM;
	Node *n = calloc(1, sizeof(Node));
	if (n == NULL) {
		free(i);
		return ERR_MEM;
	}
	n->key = strdup(key);
	i->info = info;
	i->before = NULL;
	i->rel = 1;
	n->info = i;
	if (t->root == NULL) {
		t->root = n;
		return ERR_OK;
	}
	Node *child = NULL, *parent = help_search(t->root, key, &child);
	if (child != NULL) {
		i->before = child->info;
	        i->rel += child->info->rel;	
		child->info = i;
		free(n->key);
		free(n);
		return ERR_OK;
	}
	int mark, l = 0;
	mark = strcmp(parent->key, key);
	if (mark > 0) l = 1;
	if (l) parent->left = n;
	else parent->right = n;
	return ERR_OK;
}

err tree_del(Tree *t, char *key, int rel) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	Node *del = NULL, *parent = help_search(t->root, key, &del), *child, *bl, *br;
	if (del == NULL) return ERR_BAD;
	if (del->info->before != NULL) {
		Info *now = del->info, *before = now;
		if (now->rel == rel) {
			del->info = now->before;
			free(now);
			return ERR_OK;
		}
		while (now->before != NULL) {
			before = now;
			now = now->before;
			if (now->rel == rel) {
				before->before = now->before;
				free(now);
				return ERR_OK;
			}	
		}
		return ERR_BAD;
	}
	if (rel != del->info->rel) return ERR_BAD;
	bl = del->left;
	br = del->right;
	if (bl == NULL || br == NULL) {
		if (bl == NULL) child = br;
		else child = bl;
		if (del == t->root) t->root = child;
		else {
			int branch = 0, mark = strcmp(parent->key, key);
			if (mark < 0) branch = 1;
			if (branch == 1) parent->right = child;
			else parent->left = child;

		}
		free(del->key);
		free(del->info);
		free(del);
	}
	else {
		Node *new_child = del->right, *new_parent = del;
		while (new_child->left != NULL) {
			new_parent = new_child;
			new_child = new_child->left;
		}
		free(del->key);
		free(del->info);
		del->key = strdup(new_child->key);
		del->info = new_child->info;
		if (new_parent == del) new_parent->right = new_child->right;
		else new_parent->left = new_child->right;
		free(new_child->key);
	        free(new_child);	
	}
	return ERR_OK;	
}


err tree_search(Tree *t, char *key, int rel, Info **info) {
	if (t == NULL || rel < 0) return ERR_BAD;
	Node *child = NULL, *n = help_search(t->root, key, &child);
	if (child == NULL) return ERR_BAD;
	Info *i = child->info;
	if (rel > i->rel) return ERR_BAD;
	if (rel == 0) {
		*info = i;
		return ERR_OK;
	}
	while (i != NULL) {
		if (i->rel == rel) {
			*info = i;
			return ERR_OK;
		}
		i = i->before;
	}
	*info = NULL;
	return ERR_BAD;	
}

err tree_search_max(Tree *t, int rel, Info **info) {
	if (t == NULL || rel < 0) return ERR_BAD;
	Node *baby = t->root, *perent;
	int l = -1;
	while (baby != NULL) {
		perent = baby;
		baby = baby->right;
	}
	Info *i = perent->info;
	if (rel == 0) {
		*info = i;
		return ERR_OK;
	}
	if (rel > i->rel) return ERR_BAD;
	while (i != NULL) {
		if (i->rel == rel) {
			*info = i;
			return ERR_OK;
		}
		i = i->before;
	}
	return ERR_BAD;	
}

err tree_print_like_tree(Tree *t) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	int top = 0, mark;
	Stack *s;
	mark = stack_create(&s);
	if (mark == ERR_MEM) return ERR_MEM;
	Cell *c = calloc(1, sizeof(Cell));
	if (c == NULL) return ERR_MEM;
	c->node = t->root;
	c->last = t->root->left == NULL || t->root->right == NULL;
	mark = stack_push(s, c);
	if (mark == ERR_MEM) return ERR_MEM;
	while (s->size > 0) {
		Cell *cur = stack_pop(s);
		for (int i = 0; i < cur->level - 1; i++) printf("           ");
		if (cur->last && t->root != cur->node) {
			if (cur->right == 1) printf("\\__right__ ");
			else printf("\\__left___ ");
		}
		else if (cur->last == 0 && t->root != cur->node) printf("|--------- ");
		printf("%s: (", cur->node->key);
		Info *i = cur->node->info;
       		while (i != NULL) {
			if (i != cur->node->info) printf(" "); 
			printf("%d", i->info);
			i = i->before;
		}
		printf(")\n");

		if (cur->node->right != NULL) {
			Cell *c = malloc(sizeof(Cell));
			if (c == NULL) return ERR_MEM;
			c->node = cur->node->right;
			c->level = cur->level + 1;
		        c->last = 1;
			c->right = 1;
			mark = stack_push(s, c);
			if (mark == ERR_MEM) return ERR_MEM;
		}
		if (cur->node->left != NULL) {
			Cell *c = malloc(sizeof(Cell));
			if (c == NULL) return ERR_MEM;
			c->node = cur->node->left;
			c->level = cur->level + 1;
			c->last = cur->node->right == NULL;
			c->right = 0;
			mark = stack_push(s, c);
			if (mark == ERR_MEM) return ERR_MEM;
		}
		free(cur);
	}
	stack_free(s);
	return ERR_OK;
}

err tree_free(Tree *t) {
	if (t == NULL) return ERR_OK;
	if (t->root == NULL) {
		free(t);
		return ERR_OK;
	}
	int top = 0, mark;
	Stack *s;
	mark = stack_create(&s);
	if (mark == ERR_MEM) return ERR_MEM;
	Cell *c = calloc(1, sizeof(Cell));
	if (c == NULL) return ERR_MEM;
       	c->node = t->root;
	mark = stack_push(s, c);
	if (mark == ERR_MEM) return ERR_MEM;
	while (s->size > 0) {
		Cell *cur = stack_pop(s);
		if (cur->node->right != NULL) {
			Cell *c = calloc(1, sizeof(Cell));
			if (c == NULL) return ERR_MEM;
			c->node = cur->node->right;
			mark = stack_push(s, c);
			if (mark == ERR_MEM) return ERR_MEM;
		}
		if (cur->node->left != NULL) {
			Cell *c = calloc(1, sizeof(Cell));
			if (c == NULL) return ERR_MEM;
			c->node = cur->node->left;
			mark = stack_push(s, c);
			if (mark == ERR_MEM) return ERR_MEM;
		}
		free(cur->node->key);
		Info *i1 = cur->node->info, *i2;
		while (i1 != NULL) {
			i2 = i1->before;
			free(i1);
			i1 = i2;
		}
		free(cur->node);
		free(cur);
	}
	stack_free(s);
	free(t);
	return ERR_OK;
}

err tree_print_round(Tree *t) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	Stack *s;
	int mem = 1000, mark = stack_create(&s);
	if (mark == ERR_MEM) return ERR_MEM;
	Cell *c = calloc(1, sizeof(Cell));
	if (c == NULL) return ERR_MEM;
	c->node = t->root;
       	mark = stack_push(s, c);
	if (mark == ERR_MEM) return ERR_MEM;
	while (s->size > 0) {
		Cell *cur = stack_pop(s);
		if (cur->last == 1) {
			printf("(%s: ", cur->node->key);
			Info *i = cur->node->info;
       			while (i != NULL) {
				if (i != cur->node->info) printf(" "); 
				printf("%d", i->info);
				i = i->before;
			}
			printf(")   ");
		}
		else {
			if (cur->node->left != NULL) {
				Cell *c = calloc(1, sizeof(Cell));
				if (c == NULL) return ERR_MEM;
				c->node = cur->node->left;
				mark = stack_push(s, c);
				if (mark == ERR_MEM) return ERR_MEM;
			}
			Cell *c = calloc(1, sizeof(Cell));
			if (c == NULL) return ERR_MEM;
			c->node = cur->node;
       			c->last = 1;
			mark = stack_push(s, c);
			if (mark == ERR_MEM) return ERR_MEM;
			if (cur->node->right != NULL) {
				Cell *c = calloc(1, sizeof(Cell));
				if (c == NULL) return ERR_MEM;
				c->node = cur->node->right;
				mark = stack_push(s, c);
				if (mark == ERR_MEM) return ERR_MEM;
			}
		}
		free(cur);
	}
	printf("\n");
	stack_free(s);
	return ERR_OK;
}

err tree_generate(Tree *t, size_t count) {
	int len, mark;
	unsigned int info;
	char *key;
	for (int i = 0; i < count; i++) {
		key = random_key(20);
		info = (unsigned int)(rand() / 1000000); 
		mark = tree_insert(t, key, info);
		free(key);
		if (mark == ERR_BAD) return ERR_BAD;
		if (mark == ERR_MEM) return ERR_MEM;
	}
	return ERR_OK;	
}

void help_print_graphviz(FILE *file, Node *n) {
	if (n == NULL) return;
	fprintf(file, " \"%p\" [label=\"%s\\n(", (void*)n, n->key);
	Info *i = n->info;
       	while (i != NULL) {
		if (i != n->info) fprintf(file, " "); 
		fprintf(file, "%d", i->info);
		i = i->before;
	}
	fprintf(file, ")\"];\n");
	if (n->left != NULL) {
		fprintf(file, " \"%p\" -> \"%p\";\n", (void*)n, n->left);
		help_print_graphviz(file, n->left);
	}
	if (n->right != NULL) {
		fprintf(file, " \"%p\" -> \"%p\";\n", (void*)n, n->right);
		help_print_graphviz(file, n->right);
	}
}

err tree_print_graphviz(Tree *t, char *namef) {
	if (t == NULL || namef == NULL) return ERR_BAD;
	FILE *f = fopen(namef, "w");
	if (f == NULL) return ERR_FILE;
	fprintf(f, "digraph Tree {\n");
	fprintf(f, "  node [shape=box, style=rounded, fontname=\"Roboto\"];\n");
	fprintf(f, "  edje [arrowhead=vee];\n");
	if (t->root != NULL) {
		help_print_graphviz(f, t->root);
	}
	else fprintf(f, " \"empty\" [label=\"Empty tree\"];\n");
	fprintf(f, "}\n");
	fclose(f);
	return ERR_OK;
}
