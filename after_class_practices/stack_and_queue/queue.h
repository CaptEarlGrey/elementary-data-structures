#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int *arr;
    int capacity;
    int size; //size of the current queue
    int front;
    int back;
} queue;

bool isEmpty(queue *q);
bool isFull(queue *q);
queue *create(int capacity);
void enqueue(queue *q, int val);
void dequeue(queue *q);
int front(queue *q);
int back(queue *q);
int size(queue *q);
void dispose(queue *q);
void empty(queue *q);
void display(queue *q);

#endif