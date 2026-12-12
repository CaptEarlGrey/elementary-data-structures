#ifndef HASH2_H
#define HASH2_H

#define TABLE_SIZE 23

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>

//hash table type two: open addressing

typedef struct{
    int key;
    int val;
} item;

typedef struct{
    item **table;
} hash_t;

extern item delete_marker;
extern item *tombstone;

item *create_item(int k, int v);
hash_t *create_hash();

//initial hash function
int hash_func_div(int k);
int hash_func_multi(int k);

//probing hash function
int probe_linear(int hashed, int i);
int probe_quadratic(int hashed, int i);

void insert(hash_t *h, int k, int v,
    int (*hash_func)(int), int (*probe_func)(int, int));
void hash_remove(hash_t *h, int k,
    int (*hash_func)(int), int (*probe_func)(int, int));
int search(hash_t *h, int k, 
    int (*hash_func)(int), int (*probe_func)(int, int));

#endif