#include <stdio.h>
#include "sorting_algorithms.h"

int main()
{
	int arr1[10] = { 2,8,7,1,3,5,10,6,4,9 };
	quick_sort(arr1, 0, 9);
	for (int i = 0; i < 10; i++) {
		printf("%d ", arr1[i]);
	}
	printf("\n");

	int arr2[10] = { 1,5,2,10,7,6,3,4,9,8 };
	counting_sort(arr2, 10, 10);
	for (int i = 0; i < 10; i++) {
		printf("%d ", arr2[i]);
	}
	printf("\n");

	int arr3[5] = { 329,457,652,839,436 };
	radix_sort(arr3, 5, 3);
	for (int i = 0; i < 5; i++) {
		printf("%d ", arr3[i]);
	}
	printf("\n");

	float arr4[10] = { 0.34, 0.78,0.17,0.39,0.26,0.72,0.94,0.21,0.12,0.68 };
	bucket_sort(arr4, 10);
	for (int i = 0; i < 10; i++) {
		printf("%.2f ", arr4[i]);
	}
	printf("\n");
}