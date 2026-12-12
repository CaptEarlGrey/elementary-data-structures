#ifndef LINKED_LIST_H_
#define LINKED_LIST_H_

typedef struct node {
	int data;
	struct node* prev;
	struct node* next;
} node;

node* init_sentinel();
node* create_node(int val);
void delete_node(node* someNode);
node* search(node* sentinel, int val);
node* insert(node* someNode, int val);
void print(node* sentinel);
node* reverse(node* sentinel);

#endif