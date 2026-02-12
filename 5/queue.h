#ifndef QUEUE_H
#define QUEUE_H
#include "base.h"

typedef struct Node {
	int v_ind;
	struct Node *next;
} Node;

typedef struct Queue {
	Node *front;
	Node *back;
} Queue;

int queue_empty(Queue *q);
err queue_create (Queue **q);
err queue_insert(Queue *q, int v_ind);
err queue_del(Queue *q, int *v_ind);
err queue_free(Queue *q);

#endif
