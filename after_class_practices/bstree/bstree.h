#ifndef BSTREE_H
#define BSTREE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct tnode{
    int data;
    struct tnode *left;
    struct tnode *right;
} tnode;

tnode *create_node(int val);
void destroy_tree(tnode *node);

tnode *find(tnode *node, int val);
tnode *find_min(tnode *node);
tnode *find_max(tnode *node);

//most important functions
tnode *insert_node(tnode *node, int val);
tnode *delete_node(tnode *node, int val);

//tree traversal
void preorder(tnode *node);
void inorder(tnode *node);
void postorder(tnode *node);

//some other functions
int tree_height(tnode *node);
bool has_path_sum(tnode *node, int sum);
tnode *mirror(tnode *node);

#endif