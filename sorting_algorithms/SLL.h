#ifndef SLL_H_
#define SLL_H_

typedef struct node {
	float data;
	struct node* next;
} node;

node* create_node(float val);
node* insert(node* someNode, float val);
node* list_insertion_sort(node* unsorted_list);

#endif