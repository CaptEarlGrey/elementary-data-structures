#include "queue.h"
#include <stdio.h>

void init_queue(queue* q)
{
	q->head = q->tail = q->length = 0;
}

void enqueue(queue* q, TNode* node)
{
	if (q->length > 100) {
		printf("Queue overflow!\n");
		return;
	}
	q->TNodeArr[q->tail] = node;
	q->tail = (q->tail + 1) % MAX;
	q->length++;
}

TNode* dequeue(queue* q)
{
	if (q->length == 0) {
		printf("Queue underflow!\n");
		return NULL;
	}
	TNode* front = q->TNodeArr[q->head];
	q->head = (q->head + 1) % MAX;
	q->length--;
	return front;
}