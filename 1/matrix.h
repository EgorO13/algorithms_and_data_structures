#ifndef MATRIX_H
#define MATRIX_H
#include "head.h"
#include "line.h"


typedef struct {
	int lines;
	Line *matr;
} Matrix;

err createm(Matrix **mat, int m);
err makem(Matrix *mat); 
void printm(Matrix *mat);
void freem(Matrix *mat);
err newm(Matrix *mat, Matrix *nmat);

#endif
