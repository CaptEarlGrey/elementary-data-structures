#ifndef STACK_H_
#define STACK_H_

#include<stdbool.h>
#define MAX 100

typedef struct Stack
{
	int arr[MAX];
	int top;
} stack;

void init_stack(stack* s);
bool stack_empty(stack* s);
void push(stack* s, int x);
int pop(stack* s);
int top(stack *s);

#endif