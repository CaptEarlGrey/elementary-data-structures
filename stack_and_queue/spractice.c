#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//reverse and matching

typedef struct {
    int capacity;
    int top;
    int *arr;
} stack;

stack* create_stack(int maxCap)
{
    stack *s;
    s = malloc(sizeof(stack));
    s->arr = malloc(sizeof(int) * maxCap);
    s->top = -1;
    s->capacity = maxCap;
    return s;
}

void push(stack* s, int val)
{
    if(s->top == s->capacity - 1){
        printf("Stack overflow");
        return;
    }
    s->arr[++s->top] = val;
}

int pop(stack* s)
{
    if(s->top == -1){
        printf("Stack undeflow");
        return -1;
    }
    int data = s->arr[s->top];
    s->top--;
    return data;
}

//reverse the stack on itself
void reverse(stack* s)
{
    stack *newStack = create_stack(s->capacity);
    while(s->top != -1){
        push(newStack, pop(s));
    }
    *s = *newStack;
}

stack* reverse2(stack* s)
{
    stack *newStack = create_stack(s->capacity);
    while(s->top != -1){
        push(newStack, pop(s));
    }
    return newStack;
}



//{[[()]]}  [](){}{}  {{()}}()  
//{[[()]]}  {}{}()[]  (){{()}}
bool isBalanced(stack* s)
{
    bool isBalanced = true;
    stack *newStack = reverse2(s);
    while(s->top < s->capacity){
        if(pop(s) != pop(newStack)){
            isBalanced = false;
            break;
        }
    }
    return isBalanced;
}

void print(stack* s)
{
    if(s->top == -1){
        return;
    }
    for(int i = 0; i < s->capacity; i++){
        printf("%d ", s->arr[i]);
    }
}

int main()
{
    //practice 1
    /**
    int cap;
    printf("Enter stack capacity:");
    scanf("%d", &cap);
    stack *s = create_stack(cap);
    for(int i = 0; i < cap; i++){
        int val;
        printf("Enter element %d: ", i);
        scanf("%d", &val);
        push(s, val);
    }
    printf("original stack: ");
    print(s);
    reverse(s);
    printf("reversed stack: ");
    print(s);
    */
    
    //practice 2


    return 0;
}