#include "queue_from_stacks.h"

void enqueue_(queue_from_stacks* q, int x)
{
	push(q->input_stack, x);
}

int dequeue_(queue_from_stacks* q)
{
	//move all elements from input_stack to output_stack when output_stack is empty
	//the bottom element (equivalent to the front element of a queue) becomes the top element of a stack
	if (stack_empty(q->output_stack)) {
		int input_length = q->input_stack->top + 1;
		for (int i = 0; i < input_length; i++) {
			push(q->output_stack, pop(q->input_stack));
		}
	}

	//if output_stack is not empty, directly pop from it
	return pop(q->output_stack);
}