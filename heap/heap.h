#ifndef HEAP_H
#define HEAP_H

#define MAX 100

#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int *arr;
    int capacity;
    int size; // current size
} heap;

static inline int parent(int idx) { return (idx - 1) / 2; }
static inline int left(int idx) { return 2 * idx + 1; }
static inline int right(int idx) { return 2 * idx + 2; }

heap *create_heap(int capacity);
void swap(heap *h, int idx1, int idx2);

void heapify_up(heap *h, int idx);
void insert_node(heap *h, int val);
void delete_node(heap *h, int val);
int pop_max(heap *h);
void delete_heap(heap *h);

void max_heapify(heap *h, int idx);
heap *build_max_heap(int *arr, int size);
int *heapsort1(int *arr, int size);

//-----------------------------------------------------

void min_heapify(heap *h, int idx);
heap *build_min_heap(int *arr, int size);
int *heapsort2(int *arr, int size);

#endif