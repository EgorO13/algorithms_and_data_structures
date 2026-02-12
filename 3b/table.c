#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include "base.h"
#include "table.h"
#include "private_table.h"

int help_search(Table *t, unsigned int key, int index, int *insert_index) {
	int step = t->step, cap = t->cap, i = 0, ind = index, ind1 = -1;
	Cell *v = t->vector, c = v[ind];
	while (c.busy != VIRGIN && i < cap) {
		if (c.busy == RECORDED && c.key == key) return ind;
		if (c.busy == DELETED && ind1 == -1) ind1 = ind;
		ind = (ind + step) % cap;
		c = v[ind];
		i++;
	}
	*insert_index = ind1;
	return -1;
}


int table_hash(Table *t, unsigned int key) {
	return (key % t->cap);
}

err table_create(Table **t, int step, int cap) {
	*t = calloc(1, sizeof(Table));
	if (*t == NULL) return ERR_MEM;
	Cell *v = calloc(cap, sizeof(Cell));
	if (v == NULL) {
		printf("NULL");
		free(*t);
		return ERR_MEM;
	}
	(*t)->vector = v;
	(*t)->step = step;
	(*t)->cap =(size_t)cap;
	return ERR_OK;
}

err table_search(Table *t, unsigned int key, unsigned int *info) {
	if (t == NULL || t->vector == NULL) return ERR_BAD;
	int index = table_hash(t, key), rub;
	index = help_search(t, key, index, &rub);
	if (index == -1) return ERR_BAD;
	*info = (t->vector)[index].info;
	return ERR_OK;
}

err table_insert(Table *t, unsigned int key, unsigned int info) {
	if (t == NULL || t->vector == NULL) return ERR_MEM;
	int index = table_hash(t, key), step = t->step, cap = t->cap, i = 0, index1 = -1;
	index = help_search(t, key, index, &index1);
	if (index != -1) return ERR_BAD;
	if (index1 == -1) return ERR_OVF;
	//index = index1;
	(t->vector)[index1] = (Cell){RECORDED, key, info};
	//v[index].busy = RECORDED;
	//v[index].key = key;
	//v[index].info = info;
	t->len++;
	return ERR_OK;
}

err table_del(Table *t, unsigned int key) {
	if (t == NULL || t->vector == NULL) return ERR_BAD;
	int index = table_hash(t, key), rub;
	index = help_search(t, key, index, &rub);
	if (index == -1) return ERR_BAD;
	(t->vector)[index].busy = DELETED;
	t->len--;	       	
	return ERR_OK;
}

err table_print(Table *t) {
	if (t == NULL || t->vector == NULL) return ERR_BAD;
	Cell *v = t->vector;
	for (int i = 0; i < t->cap; i++) {
		printf("| %d | %d | %d |\n", v[i].busy, v[i].key, v[i].info);
	}
	return ERR_OK;
}

err table_free(Table *t) {
	if (t != NULL) {
		if (t->vector != NULL) free(t->vector);
		free(t);
	}
	return ERR_OK;
}


