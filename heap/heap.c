#include "heap.h"

heap *create_heap(int capacity)
{
    heap *newHeap = malloc(sizeof(heap));
    newHeap->arr = malloc(sizeof(int) * capacity);
    newHeap->capacity = capacity;
    newHeap->size = 0;
    return newHeap;
}

void swap(heap *h, int idx1, int idx2)
{
    int temp = h->arr[idx1];
    h->arr[idx1] = h->arr[idx2];
    h->arr[idx2] = temp;
}

//bubble up
void heapify_up(heap *h, int idx)
{
    int p_idx = parent(idx); // parent index
    if(h->arr[idx] > h->arr[p_idx]){
        swap(h, idx, p_idx);
        heapify_up(h, p_idx);
    }
}

void insert_node(heap *h, int val)
{
    if(h == NULL)
        return;
    h->arr[h->size++] = val; //insert at array end
    heapify_up(h, h->size - 1); // h->size - 1 is inserted node's index
}

//swap the last node in the heap array with to be deleted node
//then decrement heap size
void delete_node(heap *h, int val)
{
    int idx;
    for (idx = 0; idx < h->size; idx++){
        if(h->arr[idx] == val)
            break;
    }
    if(idx == h->size)
        return;
    h->arr[idx] = h->arr[--h->size];
    if(h->arr[idx] > h->arr[parent(idx)])
        heapify_up(h, idx);
    else
        max_heapify(h, idx);
}

//delete the top element
int pop_max(heap *h)
{
    if(h == NULL || h->size == 0)
        return -1;
    int popped = h->arr[0];
    h->arr[0] = h->arr[--h->size];
    max_heapify(h, 0);
    return popped;
}

void delete_heap(heap *h)
{
    free(h->arr);
    free(h);
}

//maintain max-heap structure when a single node violates heap property
//this function only looks downward (p.s. heapify_down)
void max_heapify(heap *h, int idx)
{
    int l_idx = left(idx);
    int r_idx = right(idx);
    int largest_idx = idx; // assume current node is the largest
    //if left or right child is larger than current
    //swap current with the largest one among its children
    if(l_idx < h->size && h->arr[largest_idx] < h->arr[l_idx])
        largest_idx = l_idx;
    if(r_idx < h->size && h->arr[largest_idx] < h->arr[r_idx])
        largest_idx = r_idx;
    if(largest_idx != idx){// means node needs to be swapped
        swap(h, idx, largest_idx);
        max_heapify(h, largest_idx); // recursively call it on such node
    }
}

//build a max-heap from an array
heap *build_max_heap(int *arr, int size)
{
    heap *newHeap = create_heap(MAX);
    newHeap->size = size;
    //we choose shallow copy here to ensure heapsort is O(nlogn)
    newHeap->arr = arr;
    //for a heap with 0-index, size / 2 to size - 1 are all leaves
    //so we apply max_heapify on the non-leaf nodes
    for (int i = size / 2 - 1; i >= 0; i--)
        max_heapify(newHeap, i);
    return newHeap;
}

//increasing order
//1. swap first element with last element in the heap array
//2. reduce heap size so the last element (now the largest) won't change
//3. apply max_heapify on the first element so the current largest
//element will be moved to the front of array, go back to step 1
int *heapsort1(int *arr, int size)
{
    heap *h = build_max_heap(arr, size);
    for (int i = size - 1; i >= 1; i--){
        //the root is always the current tree's largest element
        swap(h, i, 0);
        h->size--;
        max_heapify(h, 0);
    }
    int *sorted = h->arr;
    free(h);
    return sorted;
}



//---------------------------------------------------------------------

//similarly, we can create a min-heap

void min_heapify(heap *h, int idx)
{
    int l_idx = left(idx);
    int r_idx = right(idx);
    int smallest_idx = idx;
    if(l_idx < h->size && h->arr[smallest_idx] > h->arr[l_idx])
        smallest_idx = l_idx;
    if(r_idx < h->size && h->arr[smallest_idx] > h->arr[r_idx])
        smallest_idx = r_idx;
    if(smallest_idx != idx){
        swap(h, smallest_idx, idx);
        min_heapify(h, smallest_idx);
    }
}

heap *build_min_heap(int *arr, int size)
{
    heap *newHeap = create_heap(MAX);
    newHeap->arr = arr;
    newHeap->size = size;
    for (int i = size / 2 - 1; i >= 0; i--)
        min_heapify(newHeap, i);
    return newHeap;
}

//decreasing order
int *heapsort2(int *arr, int size)
{
    heap *h = build_min_heap(arr, size);
    for (int i = size - 1; i >= 1; i--){
        swap(h, i, 0);
        h->size--;
        min_heapify(h, 0);
    }
    int *sorted = h->arr;
    free(h);
    return sorted;
}