#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#define MAX 101

#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int size;
    int capacity;
    int *arr;
} heap;

//assume index 0 is a dummy value
static inline int parent(int idx) { return idx / 2; }
static inline int left(int idx) { return idx * 2; }
static inline int right(int idx) { return idx * 2 + 1; }

heap *create_heap(int capacity);

void swap(heap *h, int idx1, int idx2);
void bubble_up(heap *h, int idx);
void bubble_down(heap *h, int idx);

void insert_val(heap *h, int val);
void delete_min(heap *h);
void delete_val(heap *h, int val);

heap *build_min_heap(int *arr, int size);
heap *heapsort(int *arr, int size);

void display_heap(heap *h);

#endif