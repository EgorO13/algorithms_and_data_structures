#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<readline/readline.h>
#include "base.h"
#include "table.h"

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
				printf("I need nummder >= 0: ");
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

char *my_readline(FILE *f) {
	char buf[81] = {0};
	char *res = NULL;
	int len = 0, n = 0;
	do {
		n = fscanf(f, "%80[^\n]", buf);
		if (n < 0 && !res) {
			return NULL;
		}
		else if (n > 0) {
			int chunk_len = strlen(buf);
			int str_len = len + chunk_len;
			res = realloc(res, str_len + 1);
			memcpy(res + len, buf, chunk_len);
			len = str_len;
		}
		else {
			fscanf(f, "%*c");
		}
	} while (n > 0);
	
	if (len > 0) {
		res[len] = '\0';
	}
	else {
		res = calloc(1, sizeof(char));
		if (res == NULL) {
			return NULL;
		}
	}
	return res;
}

int make_ui(char *s) {
	int len = strlen(s), ans = 0;
	for (int i = 0; i < len; i++) {
		char c = s[i];
		if (c >= 48 && c <= 57) {
			ans = ans * 10 + (c - 48);
		}
		else return -1;
	}
	return ans;
}

err readf(Table *t, char *namef) {
	FILE *f = fopen(namef, "r");
	if (f == NULL) {
		return ERR_FILE;
	}
	char *str_key, *str_info;
	int i = 0, mark;
	char *str = my_readline(f);
	while (str != NULL) {
		str_key = str;
		str = my_readline(f);
		if (str == NULL) {
			free(str_key);
			break;
		}
		int info = make_ui(str);
		if (info == -1) {
			free(str_key);
			free(str);
			fclose(f);
			printf("Read first %d cells\n", i);
			return ERR_OK;
		}
		i++;
		mark = add(t, str_key, info);
		free(str_key);
		free(str);
		str = my_readline(f);
	}
	fclose(f);
	return ERR_OK;
}

err readc(Table *t) {
	char *key = readline("Input key: ");
	int info = 0, mark;
	while (key != NULL) {
		if (key[0] == 0) {
			free(key);
			return ERR_OK;
		}
		printf("Input info: ");
		mark = input(&info, 1);
		if (mark == -1) {
			free(key);
			return ERR_EOF;
		}
		add(t, key, info);
		free(key);
		key = readline("Input key: ");
	}
	return ERR_EOF;
}
