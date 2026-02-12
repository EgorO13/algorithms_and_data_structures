#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <readline/readline.h>
#define OPERATORS "-+/*"
#define OPERANDS "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM "
#define DELIM " \t"

typedef enum {
	ERR_OK = 0,
	ERR_EOF = -1,
	ERR_MEM = 1,
	ERR_BAD = 1,
} err;

typedef struct Symbol {
	char *formula;
	//int len;
	struct Symbol *before;
	struct Symbol *after;
} Symbol;

typedef struct Steck {
	int len;
	Symbol *top;
	Symbol *start;
} Steck;

err in_steck(Steck *s, char *form) {
	Symbol *new = malloc(1 * sizeof(Symbol));
	if (new == NULL) {
		return ERR_MEM;
	}
	new->formula = form;
	//new->len = strlen(form);
	new->after = NULL;
	new->before = s->top;

	if ((s->top) != NULL) {
		(s->top)->after = new;
	}
	if (s->start == NULL) {
		s->start = new;
	}
	s->len += 1;
	s->top = new;
	return ERR_OK;
}

char *out_steck(Steck *s) {
	//int len = (s->top)->len;
	//*form = malloc(len *sizeof(char));
	Symbol *now = s->top;
	char *t = now->formula;	
	if (s->len == 1) {
		free(now);
		s->top = NULL;
		s->start = NULL;
		s->len = 0;
		return t;
	}
	s->top = now->before;
	free(now);
	(s->top)->after == NULL;
	s->len -= 1;	
	return t;
}
err create_steck(Steck **s) {
	*s = malloc(1 * sizeof(Steck));
	if (*s == NULL) {
		printf("ERR_MEM\n");
		return ERR_MEM;
	}
	(*s)->len = 0;
	(*s)->top = NULL;
	(*s)->start = NULL;
	return ERR_OK;
}

err free_steck(Steck *s) {
	if (s->start == NULL) {
		free(s);
		return ERR_OK;
	}
	Symbol *symb = s->start, *next;
	int lengh = s->len;
	for (int i = 0; i < lengh; i++) {
		if (symb == NULL) {
			printf("!");
			break;
		}
		next = symb->after;
		free(symb->formula);
		free(symb);
		symb = next;
	}
	free(s);
	return ERR_OK;
}

char *work_string(char *str, int len) {
	char *ans = malloc((len + 1) * sizeof(char));
	for (int i = 0; i < len; i++) {
		if (strchr(OPERANDS, str[len - i - 1]) != NULL || strchr(OPERATORS, str[len - i - 1]) != NULL) {
			ans[i] = str[len - i - 1];
		}
		else {
			printf("Bad string\n");
			free(str);
			free(ans);
			return NULL;
		}
	}
	ans[len] = '\0';
	return ans;
}

char *make_operand(char *o1, char *o2, char *operator) {
	int len1 = strlen(o1), len2 = strlen(o2);
	char *ans = malloc((2 + len1 + len2 + 1 + 1) * sizeof(char));
	memcpy(ans, "(", sizeof(char));
	memcpy(ans + 1, o1, len1 * sizeof(char));
	memcpy(ans + len1 + 1, operator, sizeof(char));
	memcpy(ans + len1 + 2, o2, len2 * sizeof(char));
	memcpy(ans + len1 + len2 + 2, ")", sizeof(char));
	ans[len1 + len2 + 3] = '\0';
	return ans;
}

err task(Steck *s, char *str) {
	char *word = strtok(str, DELIM), *o1 = NULL, *o2 = NULL, *new_op = NULL;
	while (word != NULL) {
		if (strlen(word) != 1) {
			printf("ERR_BAD\n");
			free(word);
			return ERR_BAD;
		}
		if (strchr(OPERANDS, *word) != NULL) {
			in_steck(s, word);
		}
		else {
			if (s->len < 2) {
				printf("ERR_BAD\n");
				return ERR_BAD;
			}
			o1 = out_steck(s);
			o2 = out_steck(s);
			new_op = make_operand(o1, o2, word);
			in_steck(s, new_op);
		}
		word = strtok(NULL, DELIM);
	}	
	free(word);
	printf("%d\n", s->len);
	printf("%s\n", (s->top)->formula);
	return ERR_OK;
}


int main() {
	Steck *s;
	create_steck(&s);
	char *str = NULL;
	str = readline("Input string: ");
	int len = strlen(str);
	str = work_string(str, len);
	if (str == NULL) {
		return 0;
	}
	task(s, str);
	free_steck(s);
	return 0;
}
