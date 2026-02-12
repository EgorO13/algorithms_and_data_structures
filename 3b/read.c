#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table.h"
#include "base.h"
#include "read.h"
#include "private_table.h"

typedef struct __attribute__((packed)) Head {
	char magic[8];
	size_t cap;
	size_t len;
	int step;
} Head;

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

err bin_write(Table *t, char *namef) {
	int i = 0, mark;
	FILE *file = fopen(namef, "wb");
	if (file == NULL) return ERR_FILE;
	Head h = {"ABCDEFG", t->cap, t->len, t->step};
	mark = fwrite(&h, sizeof(Head), 1, file);
	if (mark != 1) return ERR_FILE;
	Cell *v = t->vector, c;
	while (i < t->cap) {
		mark = fwrite(&(v[i]), sizeof(Cell), 1, file);
		if (mark != 1) return ERR_FILE;
	 	c = v[i];
	 	i++;
	}
	fclose(file);
	return ERR_OK;
}

err bin_read(Table **table, char *namef) {
	FILE *file = fopen(namef, "rb");
	if (file == NULL) {
		return ERR_FILE;
	}
	int i = 0, mark, marker;
	unsigned int key, info;
	Head h;
	char word[7] = "ABCDEFG";
	mark = fread(&h, sizeof(Head), 1, file);
	if (mark != 1) return ERR_FILE;
	if (*(h.magic) != *word) {
		fclose(file);
		return ERR_FILE;
	}
	marker = table_create(table, h.step, (int)h.cap);
	if (marker != ERR_OK) return ERR_BAD;
	Table *t = *table;
	t->len = h.len;
	Cell *v = t->vector;
	Cell c;
	while (i < h.cap) {
		mark = fread(&c, sizeof(Cell), 1, file);	
		if (mark != 1) return ERR_FILE;
		v[i].busy = c.busy;
		v[i].key = c.key;
		v[i].info = c.info;
		i++;
	}
	fclose(file);
	*table = t;
	return ERR_OK;
}

err simple(int step, int cap) {
	int i = 2;
	while (i <= step && i <= cap) {
		if (step % i == 0 && cap % i == 0) return ERR_BAD;
		i++;
	}
	return ERR_OK;
}
err table_input(Table **t_) {
	Table *t = *t_;
	int step = -1, cap, mark1, mark2 = ERR_OK, i = 0, key, info;
	printf("Input size: ");
	mark1 = input(&cap, 0);
	if (mark1 == ERR_EOF) return ERR_EOF;

	do {
		printf("Input step: ");
		mark1 = input(&step, 0);
		if (mark1 == ERR_EOF) return ERR_EOF;
	} while (simple(step, cap) == ERR_BAD);

	table_create(&t, step, (size_t)cap);
	printf("Input stop when key < 0\n");
	while (mark2 != ERR_BAD && t->len != t->cap) {
		printf("Input key: ");
		mark2 = input(&key, 1);
		if (mark2 == ERR_BAD) continue;
		if (mark2 == ERR_EOF) {
			*t_ = t;
			return ERR_EOF;
		}
		printf("Input info: ");
		mark2 = input(&info, 0);
		if (mark2 == ERR_EOF) {
			*t_ = t;
			return ERR_EOF;
		}
		mark1 = table_insert(t, (unsigned)key, (unsigned)info);
		if (mark1 == ERR_OVF) printf("OVF\n");
		else if(mark1 == ERR_BAD) printf("Double key\n");
		else if(mark1 == ERR_MEM) printf("No table\n");
	}
	*t_ = t;
	return ERR_OK;
}
