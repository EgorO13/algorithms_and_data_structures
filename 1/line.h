#ifndef LINE_H
#define LINE_H
#include "head.h"

typedef struct {
	int n;
	int *a;
} Line;

void printl(Line l);
err makel(Line *l);

#endif
