#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "h_files/func.h"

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


char *make_operand(char *o1, char *o2, char *oper) {
	int len1 = strlen(o1), len2 = strlen(o2);
	char *ans = malloc((len1 + len2 + 4) * sizeof(char));
	memcpy(ans, "(", sizeof(char));
	memcpy(ans + 1, o1, len1 * sizeof(char));
	memcpy(ans + len1 + 1, oper, sizeof(char));
	memcpy(ans + len1 + 2, o2, len2 * sizeof(char));
	memcpy(ans + len1 + len2 + 2, ")", sizeof(char));
	free(o1);
	free(o2);
	free(oper);
	ans[len1 + len2 + 3] = '\0';
	return ans;
}

