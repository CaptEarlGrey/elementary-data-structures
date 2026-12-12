#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdlib.h>
#include <stdio.h>

typedef struct item{
    int key;
    int val;
    struct item *next;
} item;

typedef struct{
    int size;
    int capacity;
    item **arr;
} table;

item *create_item(int key, int val);
table *create_table(int capacity);

static inline int hash_func1(int key, int capacity){
    return key % capacity;
}
static inline int hash_func2(int key, int capacity) { 
    return 1 + key % (capacity - 1); 
}
static inline double load_factor(table *t){
    return (double)t->size / t->capacity;
}

void rehash_sc(table **t);
void rehash_oa(table **t);

void insert_sc(table **t, int key, int val);
void insert_oa(table **t, int key, int val);

void delete_sc(table *t, int key);
void delete_oa(table *t, int key);

#endif