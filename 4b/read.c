#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "base.h"
#include "tree.h"
#include "read.h"
#define DELIM ", "

err input(int *n, int flag) {
	char ch = 0;
	int mark = 0;
	while (mark != 1) {
		mark = scanf("%d", n);
		scanf("%c", &ch);
		if (ch != '\n' && mark != -1) {	
			printf("I need unsigned: ");
			mark = 0;
		}
		if (mark == -1) {
			printf("EOF\n");
			return ERR_EOF;
		}
		if (mark == 1) {
			if (*n < 0 && flag == 0) {
				printf("I need nummder >= 0: ");
				mark = 0;
				continue;
			}
			else if (*n < 0 && flag == 1) {
				return ERR_BAD;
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

err tree_read(Tree *t, char *namef) {
	FILE *f = fopen(namef, "r");
	if (f == NULL) return ERR_FILE;
	char *str_info;
	int i = 0, mark;
	char *str = my_readline(f);
	while (str != NULL) {
		int key = make_ui(str);
		free(str);
		if (key == -1) {
			fclose(f);
			printf("Read first %d nodes\n", i);
			return ERR_OK;
		}
		str = my_readline(f);
		str_info = str;
		if (str == NULL) {
			free(str_info);
			break;
		}
		i++;
		mark = tree_insert(t, key, str_info);
		if (mark == ERR_MEM) {
			free(str_info);
			fclose(f);
			return ERR_MEM;
		}
		free(str_info);
		str = my_readline(f);
	}
	fclose(f);
	return ERR_OK;
}

err hard_tree_read(Tree *t, char *namef) {
	FILE *f = fopen(namef, "r");
	if (f == NULL) return ERR_FILE;
	char *str_info;
	int mark, x = 0, y = 0;
	char *str = my_readline(f);
	while (str != NULL) {
		x += 1;
		y = 0;
		char *str_key = strtok(str, DELIM);
		while (str_key != NULL) {
			y += 1;
			int key = make_ui(str_key);
			if (key != -1) {
				char *s = strdup(namef);
				mark = hard_tree_insert(t, key, x, y, s);
				if (mark == ERR_MEM) {
					free(s);
					free(str);
					fclose(f);
					return ERR_MEM;
				}
				free(s);
			}
			str_key = strtok(NULL, DELIM);	
		}
		free(str);
		str = my_readline(f);	
	}
	fclose(f);
	return ERR_OK;
}
