#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "table.h"
#include "base.h"
#include "tree_private.h"

err tree_generate(Tree *t, size_t count) {
	int len, mark;
	char *key;
	for (int i = 0; i < count; i++) {
		len = rand() % 20 + 1;
		key = malloc((len + 1) * sizeof(char));
		for (int i = 0; i < len; i++) {
			key[i] = rand() % 26 + 'a';
		}
		key[len] = '\0';
		tree_insert(t, key, info);
		info = (unsigned int)rand() / RAND_MAX * 100;
		tree_insert(t, key, info);
		free(key);
	}
	return ERR_OK;	
}
