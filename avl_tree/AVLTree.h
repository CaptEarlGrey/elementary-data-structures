#ifndef AVLTREE_H
#define AVLTREE_H

#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>

typedef struct TNode {
	int data;
	int height;
	struct TNode* left;
	struct TNode* right;
} TNode;

int get_balance_factor(TNode* node);
TNode* rotate_left(TNode* node);
TNode* rotate_right(TNode* node);
bool is_AVL(TNode* node);

TNode* create_node(int val);
int get_height(TNode* node);

//core functions of an AVL Tree
TNode* insert_node(TNode* root, int val);
TNode* delete_node(TNode* root, int val);

TNode* min_node(TNode* root);
TNode* max_node(TNode* root);
TNode* search(TNode* root, int val);
void delete_tree(TNode* root);

void print_preorder(TNode* root);
void print_inorder(TNode* root);
void print_postorder(TNode* root);
void print_levelorder(TNode* root);

#endif