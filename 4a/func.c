#include <stdlib.h>
#include <stdio.h>
#include "func.h"

char *random_key(int len) {
	char *key;
	key = malloc((len + 1) * sizeof(char));
	for (int i = 0; i < len; i++) {
		key[i] = rand() % 26 + 'a';
	}
	key[len] = '\0';
	return key;
}
