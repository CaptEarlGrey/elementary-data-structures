#ifndef STACK_FROM_QUEUES_H_
#define STACK_FROM_QUEUES_H_

#include "queue.h"

typedef struct {
	queue* active_queue;
	queue* helper_queue;
} stack_from_queues;

void push_(stack_from_queues* s, int x);
int pop_(stack_from_queues* s);

#endif