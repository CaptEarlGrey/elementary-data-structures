#ifndef QUEUE_H_
#define QUEUE_H_

#include <stdbool.h>
#include <stdlib.h>
#define MAX 100

typedef struct {
	//treat the array as a circle
	int arr[MAX];
	int head;
	int tail;
	int length;
} queue;

void init_queue(queue* q);
void enqueue(queue* q, int x);
int dequeue(queue* q);
int front(queue* q);
int back(queue* q);
int size(queue* q);
bool queue_empty(queue* q);
void print_queue(queue *q);
void reverse_queue(queue *q);

#endif