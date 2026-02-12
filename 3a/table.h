#ifndef TABLE_H
#define TABLE_H
#include "base.h"

typedef struct Cell {
	char *key;
	unsigned int release;
	unsigned int info;
	struct Cell *next;
} Cell;

typedef struct Table {
	Cell *head;
	int len;
} Table;

void print(Table *t);
void freet(Table *t);
err add(Table *t, char *key, unsigned int info);
err del(Table *t, char *key, int rel);
err create(Table **t);
err search(Table *t, char *key, int rel, Table **nt_);

#endif
