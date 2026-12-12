#include "min_heap.h"

int main()
{
    int arr[8] = {0, 45, 36, 54, 27, 63, 72, 61};

    heap *h = build_min_heap(arr, 7);
    display_heap(h);

    delete_min(h);
    display_heap(h);

    delete_val(h, 63);
    display_heap(h);

    heap *sorted = heapsort(arr, 7);
    display_heap(sorted);

    return 0;
}