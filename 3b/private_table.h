#ifndef PRIVATE_H
#define PRIVATE_H
#include <stdlib.h>

typedef struct Cell {
	Busy busy;
	unsigned int key;
	unsigned int info;
} Cell;

typedef struct Table {
	Cell *vector;
	int step;
	size_t cap;
	size_t len;
} Table;

#endif

