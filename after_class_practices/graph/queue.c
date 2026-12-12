#include <stdio.h>
#include "queue.h"
#include "stack.h"

void init_queue(queue* q)
{
	q->head = q->tail = q->length = 0;
}

void enqueue(queue* q, int x)
{
	if (q->length == MAX) {
		printf("Queue overflow!\n");
		return;
	}
	q->arr[q->tail] = x;
	q->tail = (q->tail + 1) % MAX;
	q->length++;
}

int dequeue(queue* q)
{
	if (q->length == 0) {
		printf("Queue underflow!\n");
		return -1;
	}
	int front = q->arr[q->head];
	q->head = (q->head + 1) % MAX;
	q->length--;
	return front;
}

int front(queue * q) { return q->arr[q->head]; }
int back(queue* q) { return q->arr[q->tail]; }
int size(queue* q) { return q->length; }
bool queue_empty(queue* q) { return q->length == 0; }

void print_queue(queue *q)
{
	if(q == NULL){
		printf("Queue is empty!\n");
		return;
	}
	int curr = q->head;
	while(curr != q->tail){
		printf("%d ", q->arr[curr]);
		curr = (curr + 1) % MAX;
	}
	printf("\n");
}

void reverse_queue(queue *q)
{
	stack *temp = malloc(sizeof(stack));
	init_stack(temp);
	while(!queue_empty(q))
		push(temp, dequeue(q));
	while(!stack_empty(temp))
		enqueue(q, pop(temp));
	free(temp);
}