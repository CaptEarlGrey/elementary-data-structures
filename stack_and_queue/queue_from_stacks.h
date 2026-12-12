#ifndef QUEUE_FROM_STACKS_H_
#define QUEUE_FROM_STACKS_H_

#include "stack.h"

typedef struct {
	stack* input_stack;
	stack* output_stack;
} queue_from_stacks;

void enqueue_(queue_from_stacks* q, int x);
int dequeue_(queue_from_stacks* q);

#endif