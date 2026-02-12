#include <stdio.h>
#include <stdlib.h>
#include "head.h"
#include "func.h"
#include "line.h"


err makel(Line *l) {
	printf("Input n: ");
	int num = 0, n = 0;
	int mark = input(&n, 1);
	if (mark == ERR_EOF) {
		return ERR_EOF;
	}
	int *arr = malloc(n * sizeof(int));
	if (arr == NULL) {
		printf("mem error\n");
		return ERR_MEM;
	}
	for (int i = 0; i < n; i++ ) {
		printf("Enter arr[%d]: ", i);
		mark = input(&num, 0);
		if (mark == ERR_EOF) {
			free(arr);
			return ERR_EOF;
		}
		arr[i] = num;
	}
	l->n = n;
	l->a = arr;
	return ERR_OK;
}

void printl(Line l) {
	int *arr = l.a;
	for (int j = 0; j < l.n; j++) {
		printf("%d ", arr[j]);
	}
	printf("\n");
}
