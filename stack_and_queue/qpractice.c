#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
    int size;
    int front;
    int back;
    int capacity;
    int *arr;
} queue;

queue* create_queue(int max)
{
    queue *q = malloc(sizeof(queue));
    q->arr = malloc(sizeof(int) * max);
    q->size = q->front = q->back = 0;
    q->capacity = max;
    return q;
}

void enqueue(queue* q, int val)
{
    if(q->size == q->capacity){
        printf("queue overflow\n");
        return;
    }
    q->back = (q->back + 1 == q->capacity) ? q->back + 1 - q->capacity : q->back + 1;
    q->arr[q->back] = val;
    q->size++;
}

int dequeue(queue* q)
{
    if(q->size == 0){
        printf("queue underflow\n");
        return -1;
    }
    int data = q->arr[q->front];
    q->front = (q->front + 1 == q->capacity) ? q->front + 1 - q->capacity : q->front + 1;
    q->size--;
}

void reverse(queue* q)
{
    int *temp = malloc(sizeof(int) * q->size);
    for(int i = 0; i < q->size; i++){
        temp[i] = pop(q);
    }
    for (int i = q->size - 1; i >= 0; i++){
        enqueue(q, temp[i]);
    }
}

void display(queue* q)
{
    int i = q->front;
    
}

int main()
{
    queue *q = create_queue(10);
    enqueue(q, 1);
    enqueue(q, 2);
    enqueue(q, 3);
    enqueue(q, 4);
    enqueue(q, 5);

}