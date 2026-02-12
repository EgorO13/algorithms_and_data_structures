#include <stdio.h>
#include <stdlib.h>
#include "head.h"

err input(int *n, int flag) {
	char ch = 0;
	int mark = 0;
	while (mark != 1) {
		mark = scanf("%d", n);
		scanf("%c", &ch);
		if (ch != '\n' && mark != -1) {	
			printf("I need int: ");
			mark = 0;
		}
		if (mark == -1) {
			printf("EOF\n");
			return ERR_EOF;
		}
		if (mark == 1) {
			if (flag == 1 && *n < 0) {
				printf("I need nummder > 0: ");
				mark = 0;
				continue;
			}
			else {
				return ERR_OK;
			}
		}
		scanf("%*[^\n]");
	}
	return ERR_OK;
}

err pal(int n) {
	if (n < 0 || (n != 0 && n % 10 == 0)) {
		return ERR_BAD;
	}
	int n1 = 1, n0 = n, i = 1;
	while (n != 0) {
		n1 = n1 * 10 + (n % 10);
		i *= 10;
		n /= 10;
		if (n1 % i == n || n / 10 == n1 % i || n0 == n1 % i) { // Можно этот иф убрать и все ок будет 100%
			return ERR_OK;
		}
	}
	n1 = n1 % i;
	if (n0 == n1) {
		return ERR_OK;
	}
	return ERR_BAD;
}


