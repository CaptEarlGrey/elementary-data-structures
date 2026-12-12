#include "queue.h"

bool isEmpty(queue *q)
{
    if(q->size == 0)
        return true;
    return false;
}

bool isFull(queue *q)
{
    if(q->size == q->capacity)
        return true;
    return false;
}

queue *create(int capacity)
{
    queue *q = malloc(sizeof(queue));
    q->arr = malloc(sizeof(int) * capacity);
    q->capacity = capacity;
    q->size = q->front = 0;
    q->back = -1;
    return q;
}

void enqueue(queue *q, int val)
{
    if(isFull(q)){
        printf("Queue overflow\n");
        return;
    }
    q->back = (q->back + 1) % q->capacity;
    q->arr[q->back] = val;
    q->size++;
}

void dequeue(queue *q)
{
    if(isEmpty(q)){
        printf("Queue underflow\n");
        return;
    }
    q->front = (q->front + 1) % q->capacity;
    q->size--;
}

int front(queue *q)
{
    if(q->size == 0){
        printf("Queue is empty\n");
        return -1;
    }
    return q->arr[q->front];
}

int back(queue *q)
{
    if(q->size == 0){
        printf("Queue is empty\n");
        return -1;
    }
    return q->arr[q->back];
}

int size(queue *q)
{
    return q->size;
}

void dispose(queue *q)
{
    free(q->arr);
    free(q);
}

void empty(queue *q)
{
    q->size = q->back = 0;
    q->front = -1;
}

void display(queue *q)
{
    if(isEmpty(q)){
        printf("Queue is empty\n");
        return;
    }
    int idx = q->front;
    for (int i = 0; i < q->size; i++){
        printf("%d ", q->arr[idx]);
        idx = (idx + 1) % q->capacity;
    }
    printf("\n");
}