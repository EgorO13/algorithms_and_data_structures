#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "base.h"
#include "tree_private.h"
#include "tree.h"
#include "func.h"
//#include "stack.h"
#define A 2

void help_order(Node *node, Node **arr_node, int *index) {
	if (node == NULL) return;
	help_order(node->left, arr_node, index);
	arr_node[(*index)++] = node;
	help_order(node->right, arr_node, index);
}

void new_sizes(Tree *t, Node *n, int num) {
	Node *parent = n;
	while (parent != NULL) {
		parent->size += num;
		parent = parent->parent;
	}
}

Node *help_search(Node *root, unsigned int key, Node **parent) {
	if (root == NULL) return NULL;
	if (root->key == key) return root;
	*parent = root;
	if (root->key > key) help_search(root->left, key, parent);
	else help_search(root->right, key, parent);
}

Node *new_subtree(Node **arr_node, int ind_0, int ind_1, Node *parent) {
	if (ind_0 > ind_1) return NULL;
	int mid = (ind_1 + ind_0) / 2;
	Node *root = arr_node[mid];
	root->left = new_subtree(arr_node, ind_0, mid - 1, root);
       	root->right = new_subtree(arr_node, mid + 1, ind_1, root);
	root->parent = parent;	
	root->size = 1;
	if (root->left != NULL) root->size += root->left->size;
	if (root->right != NULL) root->size += root->right->size;
	return root;
}

err tree_create(Tree **t) {
	*t = calloc(1, sizeof(Tree));
	if (*t == NULL) return ERR_MEM;
	return ERR_OK;
}

err tree_balance(Tree *t, Node *n) {
	Node *now = n, *scapegoat = NULL;
	while (now != NULL) {
		if (now->left != NULL && now->left->size * A > now->size) scapegoat = now;
		else if (now->right != NULL && now->right->size * A > now->size) scapegoat = now;
		now = now->parent;
	}
	if (scapegoat != NULL) {
		int ind = 0;
		Node **arr_node = (Node**)malloc(scapegoat->size * sizeof(Node*));
		if (arr_node == NULL) return ERR_MEM;
		help_order(scapegoat, arr_node, &ind);
		Node *parent = scapegoat->parent, *new_n = new_subtree(arr_node, 0, scapegoat->size - 1, parent);
		if (parent == NULL) t->root = new_n;
		else if (new_n->key > parent->key) parent->right = new_n;
		else parent->left = new_n;
		free(arr_node);
	}
	return ERR_OK;
}

err tree_search(Tree *t, unsigned int key, int rel, Info **info) {
	if (t == NULL) return ERR_BAD;
	Node *parent = NULL, *sc = help_search(t->root, key, &parent);
	if (sc == NULL) return ERR_BAD;
	*info = sc->info;
	return ERR_OK;
}

err tree_search_delta(Tree *t, unsigned int key, int rel, Info **info) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	Node *par_l = t->root, *l = t->root->left, *par_r = t->root, *r = t->root->right;
	while (l != NULL) {
		par_l = l;
		l = l->left;
	}
	while (r != NULL) {
		par_r = r;
		r = r->right;
	}
	int delta_l = (par_l->key - key) * (par_l->key - key);
	int delta_r = (par_r->key - key) * (par_r->key - key);
	if (delta_l > delta_r) *info = par_l->info;
       	else *info = par_r->info;	
	return ERR_OK;
}

err tree_insert(Tree *t, unsigned int key, char *info) {
	if (t == NULL) return ERR_BAD;
	Info *i = malloc(1 * sizeof(Info));
	if (i == NULL) return ERR_MEM;
	i->info = strdup(info);
	i->before = NULL;
	i->rel = 1;
	Node *parent = NULL, *in = help_search(t->root, key, &parent);
	if (in != NULL) {
		i->before = in->info;
	        i->rel += in->info->rel;	
		in->info = i;
		return ERR_OK;
	}
	Node *n = calloc(1, sizeof(Node));
	if (n == NULL) {
		free(i->info);
		free(i);
		return ERR_MEM;
	}
	n->key = key;
	n->info = i;
	n->parent = parent;
	n->size = 1;
	if (t->root == NULL) {
		t->root = n;
		return ERR_OK;
	}
	if (parent->key > key) parent->left = n;
	else parent->right = n;
	//Node *old_parent = parent;
	new_sizes(t, parent, 1);
	int mark = tree_balance(t, parent);
	return mark;
}

err tree_del(Tree *t, unsigned int key) {
	if (t == NULL) return ERR_BAD;
	Node *parent = NULL, *del = help_search(t->root, key, &parent);
	if (del == NULL) return ERR_BAD;
	Node *l = del->left, *r = del->right, *child;
	if (del->info->before != NULL) {
		Info *info = del->info;
		while (info->before->before != NULL) info = info->before;
		free(info->before->info);
		free(info->before);
		info->before = NULL;
		return ERR_OK;
	}
	else if (l == NULL || r == NULL) {
		if (l == NULL) child = r;
		else child = l;
		if (parent == NULL) t->root = child;
		else if (key > parent->key) parent->right = child;
		else parent->left = child;
		if (child != NULL) child->parent = parent;
		free(del->info->info);
		free(del->info);
		free(del);
	}
	else {
		Node *new_child = del->right, *new_parent = del;
		while (new_child->left != NULL) {
			new_parent = new_child;
			new_child = new_child->left;
		}
		free(del->info->info);
		free(del->info);
		del->key = new_child->key;
		del->info = new_child->info;
		if (new_parent == del) new_parent->right = new_child->right;
		else new_parent->left = new_child->right;
		free(new_child);
		parent = new_parent;
	}
	new_sizes(t, parent, -1);
	int mark = tree_balance(t, parent);
	return mark;
}

err tree_order(Tree *t) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	int index = 0;
	Node **arr_node = (Node**)malloc(t->root->size * sizeof(Node*));
	if (arr_node == NULL) return ERR_MEM;
	help_order(t->root, arr_node, &index);
	for (int i = 0; i < index; i++) {
		printf("[%d: {", arr_node[i]->key);
		Info *info = (arr_node[i])->info;
		while (info != NULL) {
			printf("%s", info->info);
			info = info->before;
			if (info != NULL) printf(" ");
		}
		printf("}]   ");
	}
	printf("\n");
	free(arr_node);
	return ERR_OK;
}

void help_print_like_tree(Node *n, const char *symb, int last, int left) {
	if (n == NULL) return;
	printf("%s", symb);
	char new_symb[256];
	strcpy(new_symb, symb);
	if (last == 1) {
		printf("\\");
		strcat(new_symb, "     ");
	}
	else {
		printf("|");
		strcat(new_symb, "|    ");
	}
	if (left == 1) printf("_left__ ");
	else printf("_right_ ");
	printf("[%d: {", n->key);
	Info *info = n->info;
	while (info != NULL) {
		printf("%s", info->info);
		info = info->before;
		if (info != NULL) printf(" ");
	}
	printf("}]\n");
	int r = (n->right != NULL), l = (n->left != NULL);
	if (l) help_print_like_tree(n->left, new_symb, r == 0, 1);
	if (r) help_print_like_tree(n->right, new_symb, 1, 0);
}

err tree_print_like_tree(Tree *t) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	Node *n = t->root;
	printf("[%d: {", n->key);
	Info *info = n->info;
	while (info != NULL) {
		printf("%s", info->info);
		info = info->before;
		if (info != NULL) printf(" ");
	}
	printf("}]\n");
	int r = (n->right != NULL), l = (n->left != NULL);
	if (l) help_print_like_tree(n->left, "", r == 0, 1);
	if (r) help_print_like_tree(n->right, "", 1, 0);
	return ERR_OK;
}

void help_free(Node *n) {
	if (n == NULL) return;
	help_free(n->left);
	help_free(n->right);
	Info *i = n->info, *now;
	while (i != NULL) {
		now = i;
		i = i->before;
		free(now->info);
		free(now);
	}
	free(n);
}

err tree_free(Tree *t) {
	if (t == NULL) return ERR_OK;
	help_free(t->root);
	free(t);
	return ERR_OK;
}

err tree_generate(Tree *t, size_t count) {
	int len, mark;
	unsigned int key;
	char *info;
	for (int i = 0; i < count; i++) {
		info = random_info(3);
		key = (unsigned int)(rand() / 1000000); 
		mark = tree_insert(t, key, info);
		free(info);
		if (mark == ERR_BAD) return ERR_BAD;
		if (mark == ERR_MEM) return ERR_MEM;
	}
	return ERR_OK;	
}

void help_print_graphviz(FILE *file, Node *n) {
	if (n == NULL) return;
	fprintf(file, " \"%p\" [label=\"%d\\n(", (void*)n, n->key);
	Info *i = n->info;
       	while (i != NULL) {
		if (i != n->info) fprintf(file, " "); 
		fprintf(file, "%s", i->info);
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
	//fprintf(f, "  edje [arrowhead=vee];\n");
	if (t->root != NULL) {
		help_print_graphviz(f, t->root);
	}
	else fprintf(f, " \"empty\" [label=\"Empty tree\"];\n");
	fprintf(f, "}\n");
	fclose(f);
	return ERR_OK;
}




///////////////////HARD////////////////////////



err hard_tree_search(Tree *t, unsigned int key, Location **location) {
	if (t == NULL) return ERR_BAD;
	Node *parent = NULL, *sc = help_search(t->root, key, &parent);
	if (sc == NULL) return ERR_BAD;
	*location = sc->location;
	return ERR_OK;
}

err hard_tree_insert(Tree *t, unsigned int key, int x, int y, char *namef) {
	if (t == NULL) return ERR_BAD;
	Location *l = malloc(1 * sizeof(Info));
	if (l == NULL) return ERR_MEM;
	l->file = strdup(namef);
	l->next = NULL;
	l->x = x;
	l->y = y;
	Node *parent = NULL, *in = help_search(t->root, key, &parent);
	if (in != NULL) {
		Location *ln = in->location, *now;
		while (ln != NULL) {
			now = ln;
			ln = ln->next;
		}
		now->next = l;
		return ERR_OK;
	}
	Node *n = calloc(1, sizeof(Node));
	if (n == NULL) {
		free(l->file);
		free(l);
		return ERR_MEM;
	}
	n->key = key;
	n->location = l;
	n->parent = parent;
	n->size = 1;
	if (t->root == NULL) {
		t->root = n;
		return ERR_OK;
	}
	if (parent->key > key) parent->left = n;
	else parent->right = n;
	new_sizes(t, parent, 1);
	int mark = tree_balance(t, parent);
	return mark;
}

void hard_help_free(Node *n) {
	if (n == NULL) return;
	hard_help_free(n->left);
	hard_help_free(n->right);
	Location *l = n->location, *now;
	while (l != NULL) {
		now = l;
		l = l->next;
		free(now->file);
		free(now);
	}
	free(n);
}

err hard_tree_free(Tree *t) {
	if (t == NULL) return ERR_OK;
	hard_help_free(t->root);
	free(t);
	return ERR_OK;
}

/*void hard_help_print_like_tree(Node *n, const char *symb, int last, int left) {
	if (n == NULL) return;
	printf("%s", symb);
	char new_symb[256];
	strcpy(new_symb, symb);
	if (last == 1) {
		printf("\\");
		strcat(new_symb, "     ");
	}
	else {
		printf("|");
		strcat(new_symb, "|    ");
	}
	if (left == 1) printf("_left__ ");
	else printf("_right_ ");
	printf("[%d: {", n->key);
	Location *loc = n->location;
	while (loc != NULL) {
		printf("%d %d %s", loc->x, loc->y, loc->file);
		loc = loc->next;
		if (loc != NULL) printf(" ");
	}
	printf("}]\n");
	int r = (n->right != NULL), l = (n->left != NULL);
	if (l) hard_help_print_like_tree(n->left, new_symb, r == 0, 1);
	if (r) hard_help_print_like_tree(n->right, new_symb, 1, 0);
}

err hard_tree_print_like_tree(Tree *t) {
	if (t == NULL || t->root == NULL) return ERR_BAD;
	Node *n = t->root;
	printf("[%d: {", n->key);
	Location *loc = n->location;
	while (loc != NULL) {
		printf("%d %d %s", loc->x, loc->y, loc->file);
		loc = loc->next;
		if (loc != NULL) printf(" ");
	}
	printf("}]\n");
	int r = (n->right != NULL), l = (n->left != NULL);
	if (l) hard_help_print_like_tree(n->left, "", r == 0, 1);
	if (r) hard_help_print_like_tree(n->right, "", 1, 0);
	return ERR_OK;
}*/

