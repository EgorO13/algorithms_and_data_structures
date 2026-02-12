#include <stdlib.h>
#include <stdio.h>
#include "func.h"

char *random_info(int len) {
	char *info = malloc((len + 1) * sizeof(char));
	for (int i = 0; i < len; i++) {
		info[i] = rand() % 26 + 'a';
	}
	info[len] = '\0';
	return info;
}
