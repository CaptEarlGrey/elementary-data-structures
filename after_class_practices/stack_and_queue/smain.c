#include "stack.h"
#define MAX 100

//EX1: Balanced Delimiters
bool isOpening(char c)
{
    if(c == '{' || c == '[' || c== '(')
        return true;
    return false;
}

bool isClosing(char c)
{
    if(c == '}' || c == ']' || c == ')')
        return true;
    return false;
}

bool isMatched(char o, char c)
{
    if(o == '(' && c == ')')
        return true;
    if(o == '[' && c == ']')
        return true;
    if(o == '{' && c == '}')
        return true;
    return false;
}

bool isBalanced(char *text)
{
    stack *s = create(strlen(text));
    for(int i = 0; i < strlen(text); i++){
        if(isOpening(text[i]))
            push(s, text[i]);
        else if(isClosing(text[i])){
            if(isEmpty(s)){
                dispose(s);
                return false;
            }
            else if(!isMatched(top(s), text[i])){
                dispose(s);
                return false;
            }
            pop(s);
        }
    }
    if(isEmpty(s)){
        dispose(s);
        return true;
    }
    dispose(s);
    return false;
}

void display_result(char *text)
{
    if(isBalanced(text))
        printf("Balanced\n");
    else
        printf("Not Balanced\n");
}


//EX2: reversing stack
void reverse(stack *s)
{
    stack *n = create(s->capacity);
    while(!isEmpty(s)){
        push(n, top(s));
        pop(s);
    }
    *s = *n;
}

int main()
{
    //EX1 test:
    char *delim1 = "{{[[({})]]}}";
    char *delim2 = "[(({[]}}}))]";
    display_result(delim1);
    display_result(delim2);

    //EX2 test:
    stack *s = create(5);
    for(int i = 0; i < 5; i++)
        push(s, i);
    display(s);
    reverse(s);
    display(s);

    return 0;
}