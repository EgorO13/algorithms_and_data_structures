#include <stdio.h>
#include <stdlib.h>
#include "head.h"
#include "matrix.h"
#include "func.h"

int main() {
	int mark0 = 0, mark1 = 0, mark2 = 0, m;
	printf("Input the amount of lines: ");
	mark0 = input(&m, 1);
	if (mark0 == ERR_EOF) {
		return 1;
	}
	Matrix *mat, *ansmat;
	mark1 = createm(&mat, m);
	mark2 = createm(&ansmat, m);
	if (mark1 == ERR_MEM || mark2 == ERR_MEM) {
		return 1;
	}
	mark0 = makem(mat);
	if (mark0 == -1) {
		freem(mat);
		freem(ansmat);
		return 0;
	}
	newm(mat, ansmat);
	printf("Before:\n");
	printm(mat);
	printf("After:\n");
	printm(ansmat);
	freem(mat);
	freem(ansmat);
	return 0;
}

