#ifndef BPLUSTREE_H
#define BPLUSTREE_H

#define CAP 3
#define MIN_KEYS (CAP / 2)

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct tnode{
    int size;
    int keys[CAP];
    //only non-leaf nodes have children
    struct tnode *children[CAP + 1];
    //only leaf node is a linked list
    struct tnode *next;
    bool isLeaf;
} tnode;

tnode *create_node(bool isLeaf);

void split_node(tnode *parent, int idx);
void insert_non_full(tnode *node, int val);
void insert_val(tnode **root, int val);

void borrow_left(tnode *parent, int idx);
void borrow_right(tnode *parent, int idx);
void merge_node(tnode *parent, int idx);
void remove_key(tnode *node, int key);
void delete_helper(tnode *node, int val);
void delete_val(tnode **root, int val);

#endif