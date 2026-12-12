#include "stack.h"

bool isEmpty(stack *s)
{
    if(s->top == -1)
        return true;
    return false;
}

bool isFull(stack *s)
{
    if(s->top + 1 == s->capacity)
        return true;
    return false;
}

stack *create(int capacity)
{
    stack *s = malloc(sizeof(stack));
    s->arr = malloc(sizeof(int) * capacity);
    s->capacity = capacity;
    s->top = -1;
    return s;
}

void push(stack *s, int val)
{
    if(isFull(s)){
        printf("Stack overflow\n");
        return;
    }
    s->arr[++s->top] = val;
}

void pop(stack *s)
{
    if(isEmpty(s)){
        printf("Stack underflow\n");
        return;
    }
    s->top--;
}

int top(stack *s)
{
    if(isEmpty(s)){
        printf("Stack is empty\n");
        return -1;
    }
    return s->arr[s->top];
}

void dispose(stack *s)
{
    free(s->arr);
    free(s);
}

void empty(stack *s)
{
    s->top = -1;
}

void display(stack *s)
{
    for (int i = 0; i <= s->top; i++)
        printf("%d ", s->arr[i]);
    printf("\n");
}