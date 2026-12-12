#include "sorting_algorithms.h"
#include "SLL.h"
#include <stdlib.h>
#include <math.h>

void swap(int* a, int* b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
}

/**
* @brief this function divide the array into two parts, the middle element is the pivot, all element on its left is smaller than it, all element on its right is larger than it
* @param arr[]: an integer array
* @param beginIdx: the begin index of this array segment
* @param endIdx: the end index of this array segment
* @return index of the pivot's position in this array segment
*/
int partition(int arr[], int beginIdx, int endIdx)
{
	int i = beginIdx - 1;
	int pivot = arr[endIdx];
	for (int j = beginIdx; j < endIdx; j++) {
		if (arr[j] <= pivot) {
			i++;
			swap(&arr[i], &arr[j]);
		}
	}
	swap(&arr[i + 1], &arr[endIdx]);
	return i + 1;
}

void quick_sort(int arr[], int beginIdx, int endIdx)
{
	if (beginIdx < endIdx) {
		int pivotIdx = partition(arr, beginIdx, endIdx);
		quick_sort(arr, beginIdx, pivotIdx - 1);
		quick_sort(arr, pivotIdx + 1, endIdx);
	}
}

//whereas usual partition choose the last element in an array segment as pivot, this version randomly choose an element as pivot
int randomized_partition(int arr[], int beginIdx, int endIdx)
{
	int i = beginIdx - 1;
	int arr_size = endIdx - beginIdx + 1;
	int randomIdx = beginIdx + rand() % arr_size;
	swap(&arr[randomIdx], &arr[endIdx]);
	return partition(arr, beginIdx, endIdx);
}

void randomized_quick_sort(int arr[], int beginIdx, int endIdx)
{
	if (beginIdx < endIdx) {
		int pivotIdx = randomized_partition(arr, beginIdx, endIdx);
		quick_sort(arr, beginIdx, pivotIdx - 1);
		quick_sort(arr, pivotIdx + 1, endIdx);
	}
}

/**
* @brief assuming we know all elements are in range 0 to k, when k = O(n), this sort runs at ��(n)
* @param arr[]: an integer array
* @param len: array length
* @param max: the maximum element's value inside the array
*/
void counting_sort(int arr[], int len, int max)
{
	int* sorted_arr = (int*)malloc(len * sizeof(int));
	//calloc will automatically initiate all elements in counting_arr[] to 0
	int* counting_arr = (int*)calloc(max + 1, sizeof(int));
	//element i in arr[] appears counting_arr[i] times
	for (int i = 0; i < len; i++) {
		counting_arr[arr[i]]++;
	}
	//element <= i will occupy the first counting_arr[i] slots when sorted
	//to put it another way, once sorted, element i will occupy slot counting_arr[i-1]+1 to counting_arr[i]
	for (int i = 1; i <= max; i++) {
		counting_arr[i] = counting_arr[i] + counting_arr[i - 1];
	}
	//insert elements from back to front one by one into sorted_arr[]
	//once element i = arr[j] is inseted into slot counting_arr[i], counting_arr[i] will decrement by 1 so the next duplicate i will be inserted into slot counting_arr[i]-1
	for (int j = len - 1; j >= 0; j--) {
		sorted_arr[counting_arr[arr[j]] - 1] = arr[j];
		counting_arr[arr[j]]--;
	}
	//replace arr[] with sorted_arr[]
	for (int k = 0; k < len; k++) {
		arr[k] = sorted_arr[k];
	}
	free(sorted_arr);
	free(counting_arr);
}

/**
* @brief helper function for radix_sort, this function sort the array by pos place (e.g. if pos = 2, and arr[3] = { 488, 697, 843 }, it will sort by the tens place, so sorted_arr[3] = { 843, 488, 697 })
* @param arr[]: an integer array
* @param len: array length
* @param pos: place inside the integer
*/
void counting_sort_by_digit(int arr[], int len, int pos)
{
	int* sorted_arr = (int*)malloc(len * sizeof(int));
	int counting_arr[10] = { 0 };
	int exp = pow(10, pos);
	for (int i = 0; i < len; i++) {
		int digit = (arr[i] / exp) % 10;
		counting_arr[digit]++;
	}
	for (int i = 1; i <= 9; i++) {
		counting_arr[i] = counting_arr[i] + counting_arr[i - 1];
	}
	for (int j = len - 1; j >= 0; j--) {
		int digit = (arr[j] / exp) % 10;
		sorted_arr[counting_arr[digit] - 1] = arr[j];
		counting_arr[digit]--;
	}
	for (int k = 0; k < len; k++) {
		arr[k] = sorted_arr[k];
	}
	free(sorted_arr);
}

// a refined version of counting sort
void radix_sort(int arr[], int len, int digits)
{
	for (int i = 1; i <= digits; i++) {
		counting_sort_by_digit(arr, len, i);
	}
}

void bucket_sort(float arr[], int len)
{
	node** bucket = (node**)malloc(len * sizeof(node*));
	for (int i = 0; i < len; i++) {
		bucket[i] = NULL;
	}
	//distribute elements into buckets
	for (int i = 0; i < len; i++) {
		int index = (int)floor(len * arr[i]);
		bucket[index] = insert(bucket[index], arr[i]);
	}
	//sort each bucket
	for (int i = 0; i < len; i++) {
		bucket[i] = list_insertion_sort(bucket[i]);
	}
	//concatenate all buckets and return values into arr[]
	int arrIdx = 0;
	for (int i = 0; i < len; i++) {
		node* temp = bucket[i];
		while (temp != NULL) {
			arr[arrIdx++] = temp->data;
			node* nextNode = temp->next;
			free(temp);
			temp = nextNode;
		}
	}
	free(bucket);
}

/**
 * @brief this function merges two sorted arrays
 * @brief first array is arr[left] to arr[mid]
 * @brief second array is arr[mid + 1] to arr[right]
 * @param arr the whole
 * @param left start index of first array
 * @param mid end index of first array
 * @param right end index of second array
 */
void merge(int arr[], int left, int mid, int right)
{
	int s1 = mid - left + 1; // size of first array
	int s2 = right - mid; // size of second array
	int *t_arr = malloc(sizeof(int) * (s1 + s2)); // temp array
	int i = left;
	int j = mid + 1;
	int t_idx = 0; // index of temp array
	//merge the two sorted array into the temporary array
	while(i <= mid && j <= right){
		if(arr[i] < arr[j]){
			t_arr[t_idx] = arr[i];
			i++;
		}
		else{
			t_arr[t_idx] = arr[j];
			j++;
		}
		t_idx++;
	}
	//replace the portion in original array with the temp array
	for (int k = 0; k < s1 + s2; k++)
		arr[k + left] = t_arr[k];
	//free temp array
	free(t_arr);
}

void merge_sort(int arr[], int left, int right)
{
	if(left < right){
		int mid = (left + right) / 2;
		merge_sort(arr, left, mid);
		merge_sort(arr, mid + 1, right);
		merge(arr, left, mid, right);
	}
}