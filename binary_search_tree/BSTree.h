#ifndef BSTREE_H_
#define BSTREE_H_

#define MAX 100

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <math.h>
#include <stdbool.h>

typedef struct TNode {
	int data;
	int count; //number of duplicates
	struct TNode* left;
	struct TNode* right;
} TNode;

TNode* create(int val);
TNode* insert(TNode* root, int val);
TNode* recursive_search(TNode* root, int val);
TNode* iterative_search(TNode* root, int val);
TNode* minimum(TNode* root);
TNode* maximum(TNode* root);
TNode* parent(TNode* root, TNode* node);
TNode* transplant(TNode* root, TNode* u, TNode* v);
TNode* iterative_delete(TNode* root, int val);
TNode* recursive_delete(TNode* root, int val);
TNode* remove_min_node(TNode* root);
void preorder(TNode* root, TNode** TNodeArr, int* index);
void inorder(TNode* root, TNode** TNodeArr, int* index);
void postorder(TNode* root, TNode** TNodeArr, int* index);
void swap(int* a, int* b);
TNode* random_insert(TNode* root, int arr[], int size);
void print_tree(TNode** TNodeArr, int size);

#endif