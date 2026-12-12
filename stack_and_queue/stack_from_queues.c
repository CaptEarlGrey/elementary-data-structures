#include "stack_from_queues.h"

void push_(stack_from_queues* s, int x)
{
	enqueue(s->active_queue, x);
}

int pop_(stack_from_queues* s)
{
	//move all but the tail element from active_queue to helper_queue
	//the back element (equivalent to the top element of a stack) becomes the front element of a queue
	int active_length = s->active_queue->length;
	for (int i = 0; i < active_length - 1; i++) {
		enqueue(s->helper_queue, dequeue(s->active_queue));
	}

	//pop the remaining one element from active_queue (equivalent to the top element in a stack)
	int popped_element = dequeue(s->active_queue);

	/**
	* move all elements from helper_queue back to active_queue
	int helper_length = s->helper_queue->length;
	for (int i = 0; i < helper_length; i++) {
		enqueue(s->active_queue, dequeue(s->helper_queue));
	}
	*/

	//a faster method is simply swapping active queue and helper queue
	queue* temp = s->active_queue;
	s->active_queue = s->helper_queue;
	s->helper_queue = temp;

	return popped_element;
}