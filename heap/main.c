#include "heap.h"

int main()
{
    int arr1[10] = {1, 5, 3, 9, 10, 6, 8, 7, 2, 4};
    printf("array1: ");
    for (int i = 0; i < 10; i++)
        printf("%d ", arr1[i]);
    printf("\n");
    int *incre_arr = heapsort1(arr1, 10);
    printf("array1 after increasing heapsort: ");
    for (int i = 0; i < 10; i++)
        printf("%d ", incre_arr[i]);
    printf("\n");

    int arr2[10] = {7, 3, 10, 2, 8, 5, 9, 4, 1, 6};
    printf("array2: ");
    for (int i = 0; i < 10; i++)
        printf("%d ", arr2[i]);
    printf("\n");
    int *decre_arr = heapsort2(arr2, 10);
    printf("array2 after decreasing heapsort: ");
    for (int i = 0; i < 10; i++)
        printf("%d ", decre_arr[i]);
    printf("\n");

    return 0;
}