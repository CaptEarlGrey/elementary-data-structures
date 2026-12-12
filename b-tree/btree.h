#ifndef BTREE_H
#define BTREE_H

//maximum keys capacity
#define CAP 3 
//minimum keys for non-leaf node
#define MIN_KEYS (CAP / 2)

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct tnode{
    int size; // current keys count
    int keys[CAP];
    struct tnode *children[CAP + 1];
    bool isLeaf;
} tnode;

tnode *create_node(bool isLeaf);

void split_node(tnode *parent, int idx);
void insert_non_full(tnode *node, int val);
void insert_val(tnode **root, int val);

int find_key(tnode *node, int key);
int predecessor(tnode *node);
int successor(tnode *node);
int remove_key(int *arr, int *size, int idx);
tnode *remove_child(tnode *node, int idx);
void merge_node(tnode *parent, int idx);
void rotate_left(tnode *parent, int target_idx);
void rotate_right(tnode *parent, int target_idx);
void delete_helper(tnode *node, int val);
void delete_val(tnode **root, int val);

void preorder(tnode *root);
void postorder(tnode *root);
void inorder(tnode *root);

#endif
