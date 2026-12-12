#include "queue.h"

//EX1: reverse queue
void reverse(queue *q)
{
    int s = size(q);
    int *temp = malloc(sizeof(int) * s);
    int top = -1; //think of temp as a stack
    while(!isEmpty(q)){
        temp[++top] = front(q);
        dequeue(q);
    }
    while(top != -1)
        enqueue(q, temp[top--]);
    free(temp);
}

//EX2: delete the first nth element
void delete_nth(queue *q, int n)
{
    if(q->size < n){
        printf("Invalid deletion");
        return;
    }
    for (int i = 0; i < n; i++)
        dequeue(q);
}

int main()
{
    queue *q = create(5);
    for (int i = 0; i < 5; i++)
        enqueue(q, i);
    display(q); //0 1 2 3 4
    reverse(q);
    display(q); //4 3 2 1 0
    delete_nth(q, 3);
    display(q); //1 0
    return 0;
}