#include <stdlib.h>
#include <stdio.h>
#include "base.h"
#include "private_graph.h"
#include "queue.h"

int queue_empty(Queue *q) {
	return q->back == NULL;
}
err queue_create (Queue **q) {
	Queue *new_q = calloc(1, sizeof(Queue));
	if (new_q == NULL) return ERR_MEM;
	*q = new_q;
	return ERR_OK;
}

err queue_insert(Queue *q, int v_ind) {
	if (q == NULL) return ERR_BAD;
	Node *new = malloc(sizeof(Node));
	if (new == NULL) return ERR_BAD;
	new->v_ind = v_ind;
	new->next = NULL;
	if (q->back == NULL) {
		q->back = new;
		q->front = new;
		return ERR_OK;
	}
	q->back->next = new;
	q->back = new;
	return ERR_OK;
}

err queue_del(Queue *q, int *v_ind) {
	if (q->front == NULL) return ERR_BAD;
	Node *d = q->front;
	int now_ind = d->v_ind;
	q->front = q->front->next;
	if (q->front == NULL) q->back = NULL;
	free(d);
	*v_ind = now_ind;
	return ERR_OK;	
}

err queue_free(Queue *q) {
	if (q == NULL) return ERR_OK;
	Node *n = q->front, *p;
	while (n != NULL) {
		p = n;
		n = n->next;
		free(p);
	}
	free(q);
}

