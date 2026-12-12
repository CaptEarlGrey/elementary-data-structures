#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

node* init_sentinel()
{
	node* sentinel = (node*)malloc(sizeof(node));
	sentinel->prev = sentinel->next = sentinel;
	return sentinel;
}

node* create_node(int val)
{
	node* newNode = (node*)malloc(sizeof(node));
	newNode->data = val;
	newNode->prev = newNode->next = NULL;
	return newNode;
}

void delete_node(node* someNode)
{
	node* prevNode = someNode->prev;
	node* nextNode = someNode->next;
	prevNode->next = nextNode;
	nextNode->prev = prevNode;
	free(someNode);
}

node* search(node* sentinel, int val)
{
	node* current = sentinel->next;
	while (current != sentinel) {
		if (current->data == val)
			return current;
		current = current->next;
	}
	return NULL;
}

node* insert(node* someNode, int val)
{
	node* newNode = create_node(val);
	newNode->prev = someNode;
	newNode->next = someNode->next;
	someNode->next->prev = newNode;
	someNode->next = newNode;
	return newNode;
}

void print(node* sentinel)
{
	int count = 0;
	node* current = sentinel->next;
	while (current != sentinel) {
		count++;
		printf("Element %d: %d\n", count, current->data);
		current = current->next;
	}
	if (count == 0) {
		printf("List is empty\n");
	}
}

node* reverse(node* sentinel)
{
	node* current = sentinel;
	do {
		node* temp = current->next;
		current->next = current->prev;
		current->prev = temp;
		current = current->prev;
	} while (current != sentinel);
	return current;
}
