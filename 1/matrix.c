#include <stdio.h>
#include <stdlib.h>
#include "head.h"
#include "func.h"
#include "line.h"
#include "matrix.h"

err createm(Matrix **mat, int m) {
	*mat = malloc(1 * sizeof(Matrix));
	Line *l = calloc(m, sizeof(Line));
	if (l == NULL || *mat == NULL) {
		return ERR_MEM;
	}
	(*mat)->lines = m;
	(*mat)->matr = l;
	if (l == NULL) {
		return ERR_MEM;
	}
	return ERR_OK;
}

err makem(Matrix *mat) {
	int mark = 0, m = mat->lines;
	Line *l = mat->matr;
	for (int i = 0; i < m; i++) {
		mark = makel(&l[i]);
		if (mark == ERR_EOF) {
			mat->lines = i;
			mat->matr = l;
			return ERR_EOF;
		}
	}
	return ERR_OK;
}

void printm(Matrix *mat) {
	int m = mat->lines;
	Line *l = mat->matr;
	for (int i = 0; i < m; i++) {
		printl(l[i]);
	}
}

void freem(Matrix *mat) {
	Line *l = mat->matr;
	int len = mat->lines;	
	for (int i = 0; i < len; i++) {
		if (l[i].a != NULL) {
			free(l[i].a);
		}
	}
	free(l);
	free(mat);
}

err newm(Matrix *mat, Matrix *nmat) {
	int m = mat->lines, nj = 0;
	Line *l = mat->matr;
	Line *nl = nmat->matr;
	for (int i = 0; i < m; i++) {
		int *arr = l[i].a;
		int *narr = malloc(l[i].n * sizeof(int));
		if (narr == NULL) {
			printf("mem error\n"); 
			return ERR_MEM;
		}
		nj = 0;
		for (int j = 0; j < l[i].n; j++) {
			if (pal(arr[j]) == ERR_OK) {
				narr[nj] = arr[j];
				nj++;
			}
		}
		if (nj > 0) {
			narr = realloc(narr, nj * sizeof(int));
			if (narr == NULL) {
				printf("mem error\n");
				return ERR_MEM;
			}
		}
		nl[i].n = nj;
		nl[i].a = narr;

	}
	//nmat->matr = nl;
	return ERR_OK;
}
