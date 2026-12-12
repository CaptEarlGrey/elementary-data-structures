#include "min_heap.h"

heap *create_heap(int capacity)
{
    heap *h = malloc(sizeof(heap));
    h->size = 0;
    h->capacity = capacity;
    h->arr = calloc(capacity, sizeof(int));
    return h;
}

void swap(heap *h, int idx1, int idx2)
{
    if(h != NULL){
        int temp = h->arr[idx1];
        h->arr[idx1] = h->arr[idx2];
        h->arr[idx2] = temp;
    }
}

//compare current node's value with parent
//if current is smaller than parent, swap them
void bubble_up(heap *h, int idx)
{
    if(h == NULL)
        return;
    int p_idx = parent(idx);
    if(h->arr[idx] < h->arr[p_idx]){
        swap(h, idx, p_idx);
        bubble_up(h, p_idx);
    }
}

//compare current node's value with left and right
//if left or right is smaller than current, swap current with the smallest
//note: bubble down assumes the tree underneath it is already a min heap
void bubble_down(heap *h, int idx)
{
    if(h == NULL)
        return;
    int l_idx = left(idx);
    int r_idx = right(idx);
    int s_idx = idx; // assume current is the smallest now
    if(l_idx <= h->size && h->arr[s_idx] > h->arr[l_idx])
        s_idx = l_idx;
    if(r_idx <= h->size && h->arr[s_idx] > h->arr[r_idx])
        s_idx = r_idx;
    if(s_idx != idx){
        swap(h, idx, s_idx);
        bubble_down(h, s_idx);
    }
}

//insert new value at the end first, then apply bubble_up to it 
void insert_val(heap *h, int val)
{
    h->arr[++h->size] = val;
    bubble_up(h, h->size);
}

//swap first node with last node, decrease heap size
//then apply bubble_down to first node
void delete_min(heap *h)
{
    swap(h, 1, h->size);
    h->size--;
    bubble_down(h, 1);
}

//if found, swap current node with last node, decrease heap size, 
//then apply bubble up or down according to the current value
void delete_val(heap *h, int val)
{
    int idx;
    for (idx = 1; idx <= h->size; idx++){
        if(h->arr[idx] == val)
            break;
    }
    if(idx > h->size)
        return; // not found
    swap(h, idx, h->size);
    h->size--;
    //decide whether to bubble up or down
    if(h->arr[idx] < h->arr[parent(idx)])
        bubble_up(h, idx);
    else
        bubble_down(h, idx);
}

//apply bubble_down on all non leaf nodes
heap *build_min_heap(int *arr, int size)
{
    heap *h = create_heap(MAX);
    h->arr = arr;
    h->size = size;
    for (int i = size / 2; i >= 1; i--)
        bubble_down(h, i);
    return h;
}

//swap first element with last element, decrease heap size
//apply bubble_down on first element, repeat for heap size times
heap *heapsort(int *arr, int size)
{
    heap *h = build_min_heap(arr, size);
    while(h->size >= 1){
        swap(h, 1, h->size);
        h->size--;
        bubble_down(h, 1);
    }
    h->size = size;
    return h;
}

void display_heap(heap *h)
{
    if(h != NULL){
        for (int i = 1; i <= h->size; i++)
            printf("%d ", h->arr[i]);
        printf("\n");
    }
}