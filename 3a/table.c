#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "table.h"

int relt(Table *t, char* key) {
	int ans = 0;
	Cell *now = t->head;
	for (int i = 0; i < t->len; i++) {
		if (strcmp(now->key, key) == 0) { //
			return now->release + 1;
		}
		now = now->next;
	}
	return 1;
}

err create(Table **t) {
	*t = calloc(1, sizeof(Table));
	if (*t == NULL) return ERR_MEM;
	return ERR_OK;
}

err add(Table *t, char *key, unsigned int info) {
	if (t == NULL || key == NULL) return ERR_BAD;
	Cell *new = malloc(1 * sizeof(Cell));
	if (new == NULL) return ERR_MEM;
	char *nkey = strdup(key);
	new->key = nkey;
	new->release = relt(t, key);
	new->info = info;
	new->next = NULL;
	new ->next = t->head;
	t->head = new;
	t->len += 1;
	return ERR_OK;
}

err del(Table *t, char *key, int rel) {
	if (t == NULL || key == NULL || t->head == NULL) return ERR_BAD;
	int n = 0, marker1 = 1, marker2 = 1, len = t->len;
	Cell *last = t->head, *now = last->next;
	for (int i = 0; i < len - 1; i++) {
		if (strcmp(now->key, key) == 0) {         //
			if (rel == -1 || rel == now->release) {
				last->next = now->next;
				free(now->key);
				free(now);
				now = last->next;
				t->len--;
				continue;
			}
		}
		last = now;
		now = now->next;
	}
	now = t->head;	
	if (strcmp(now->key, key) == 0) {         //
		if (rel == -1 || rel == now->release) {
			t->head = now->next;
			free(now->key);
			free(now);
			t->len--;
		}
	}
	if (len == t->len) return ERR_BAD;
	return ERR_OK;
}

err search(Table *t, char *key, int rel, Table **nt_) {
	if (t == NULL || key == NULL || t->head == NULL) return ERR_BAD;
	int mark = create(nt_);
	Table *nt = *nt_;
	if (mark == ERR_MEM) return ERR_MEM;
	Cell *now = t->head;
	for (int i = 0; i < t->len; i++) {
		if (strcmp(now->key, key) == 0) {          //
			if (rel == -1) {
				mark = add(nt, key, now->info);
				if (mark == ERR_MEM) return ERR_MEM;
				if (mark == ERR_BAD) return ERR_BAD;
			}
			if (now->release == rel) {
				mark = add(nt, key, now->info);
				if (mark == ERR_MEM) return ERR_MEM;
				if (mark == ERR_BAD) return ERR_BAD;
				return ERR_OK;
			}

		}
		now = now->next;
	}
	*nt_ = nt;
	if (nt->len == 0) return ERR_BAD; 
	return ERR_OK;
}

void freet(Table *t) {
	if (t == NULL) return;
	Cell *now = t->head, *next;
	for (int i = 0; i < t->len; i++) {
		next = now->next;
		free(now->key);
		free(now);
		now = next;
	}
	free(t);
}

void print(Table *t) {
	if (t == NULL) return;
	Cell *now = t->head;
	for (int i = 0; i < t->len; i++) {
		printf(" %s | %d | %d \n", now->key, now->release, now->info);
		now = now->next;
	}
}
