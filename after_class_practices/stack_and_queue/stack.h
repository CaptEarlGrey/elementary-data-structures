#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int *arr;
    int capacity;
    int top;
} stack;

bool isEmpty(stack *s);
bool isFull(stack *s);
stack *create(int capacity);
void push(stack *s, int val);
void pop(stack *s);
int top(stack *s);
void dispose(stack *s);
void empty(stack *s);
void display(stack *s);

#endif