#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include "table.h"
#include "base.h"
#include "read.h"

err case_readf(Table **t_) {
	Table *t = *t_;
	int mark1;
	if (t->head != NULL) {
		freet(*t_);
		mark1 = create(&t);
		if (mark1 != ERR_OK) return ERR_MEM;
		printf("Free table\nLet's make new table\n");

	}
	char* f = readline("Input name file: ");
	if (f == NULL) return ERR_EOF;
	mark1 = readf(t, f);
	if (mark1 == ERR_FILE) printf("Bad file, back to menu\n");
	free(f);
	*t_ = t;
	return ERR_OK;
}

err case_readc(Table **t_) {
	Table *t = *t_;
	int mark1;
	if (t->head != NULL) {
		freet(*t_);
		mark1 = create(&t);
		printf("Free table\nLet's make new table\n");
	       	if (mark1 != ERR_OK) return ERR_MEM;
	}
	mark1 = readc(t);
	if (mark1 == ERR_EOF) return ERR_EOF;
	*t_ = t;
	return ERR_OK;
}

err case_search(Table *t) {
	/*if (t->head == NULL) {
		printf("I need table\n");
		return ERR_OK;
	}*/
	char* s = readline("Input serch key: ");
	if (s == NULL) return ERR_EOF;
	printf("Input release or -1: ");
	int rel, mark, mark1 = scanf("%d", &rel);
	if (mark1 == 1) {
		Table *nt = NULL;
		mark = search(t, s, rel, &nt);
		if (mark != ERR_OK) printf("Can't serch, back to menu\n");
		else print(nt);
		freet(nt);
	}
	free(s);
	if (mark1 == -1) return ERR_EOF;
	else if (mark1 == 0) printf("Bad input, back to menu\n");
	scanf("%*[^\n]");
	return ERR_OK;
}

err case_del(Table *t) {
	/*if (t->head == NULL) {
		printf("I need table\n");
		return ERR_OK;
	}*/
	char* d = readline("Input del key: ");
	if (d == NULL) return ERR_EOF;
	printf("Input release or -1: ");
	int rel, mark, mark1 = scanf("%d", &rel);
	if (mark1 == 1) {
		mark = del(t, d, rel);
		if (mark != ERR_OK) printf("Can't del, back to menu\n");
	}
	free(d);
	if (mark1 == -1) return ERR_EOF;
	else if (mark1 == 0) printf("Bad input, back to menu\n");
	scanf("%*[^\n]");
	return ERR_OK;
}

err case_add(Table *t) {
	/*if (t->head == NULL) {
		printf("I need table\n");
		return ERR_OK;
	}*/
	char* a = readline("Input key: ");
	if (a == NULL) return ERR_EOF;
	printf("Input info (uint): ");
	int info, mark, mark1 = scanf("%d", &info);
	if (mark1 == 1) {
		if (info >= 0) {
			mark = add(t, a, info);
			if (mark != ERR_OK) printf("Can't add, back to menu\n");
		}
		else mark1 = 0;
			//printf("I need uint, back to menu\n");
			//return ERR_OK;
		//}
	}
	free(a);
	if (mark1 == -1) return ERR_EOF;
	else if (mark1 == 0) printf("Bad input, back to menu\n");
	scanf("%*[^\n]");
	return ERR_OK;
}

