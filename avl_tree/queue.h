#ifndef QUEUE_H
#define QUEUE_H

#define MAX 100
#include "AVLTree.h"

typedef struct {
	int data;
	int head;
	int tail;
	int length;
	TNode* TNodeArr[MAX];
} queue;

void init_queue(queue* q);
void enqueue(queue* q, TNode* node);
TNode* dequeue(queue* q);

#endif