#ifndef HASH1_H
#define HASH1_H

#define TABLE_SIZE 16

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <assert.h>

//hash table type one: separate chaining

typedef struct node{
    int key;
    int val;
    struct node *next;
} node;

typedef struct{
    node **table;
} hash_t;

node *create_node(int k, int v);
hash_t *create_hash();

int hash_func_div(int k);
int hash_func_multi(int k);

void insert(hash_t *h, int k, int v, int (*hash_func)(int));
void hash_remove(hash_t *h, int k, int (*hash_func)(int));
int search(hash_t *h, int k, int (*hash_func)(int));

#endif