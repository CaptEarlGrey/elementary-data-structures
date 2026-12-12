#include<stdio.h>
#include "stack.h"

void init_stack(stack* s)
{
	s->top = -1;
}

bool stack_empty(stack* s)
{
	return s->top == -1;
}

void push(stack* s, int x)
{
	if (s->top == MAX - 1) {
		printf("Stack overflow!\n");
		return;
	}
	s->arr[++s->top] = x;
}

int pop(stack* s)
{
	if (s->top == -1) {
		printf("Stack underflow!\n");
		return -1;
	}
	return s->arr[s->top--];
}

int top(stack *s)
{
	return s->arr[s->top];
}