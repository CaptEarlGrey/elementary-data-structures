#include "sorting.h"

#include <stdlib.h>
#include <math.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insertion_sort(int arr[], int size){
    for (int i = 1; i < size; i++){
        int curr = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > curr){
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = curr;
    }
}

void bubble_sort(int arr[], int size){
    for (int i = 0; i < size - 1; i++){
        for(int j = 0; j < size - i - 1; j++){
            if(arr[j] > arr[j + 1])
                swap(&arr[j], &arr[j + 1]);
        }
    }
}

int partition(int arr[], int left, int right){
    int pivot = arr[left];
    int i = left;
    for (int j = left + 1; j <= right; j++){
        if(arr[j] < pivot)
            swap(&arr[++i], &arr[j]);
    }
    swap(&arr[left], &arr[i]);
    return i;
}

void quick_sort(int arr[], int left, int right){
    if(left < right){
        int i = partition(arr, left, right);
        quick_sort(arr, left, i - 1);
        quick_sort(arr, i + 1, right);
    }
}

int randomized_partition(int arr[], int left, int right){
    int idx = left + rand() % (right - left + 1);
    swap(&arr[left], &arr[idx]);
    return partition(arr, left, right);
}

void randomized_quick_sort(int arr[], int left, int right){
    if(left < right){
        int i = randomized_partition(arr, left, right);
        randomized_quick_sort(arr, left, i - 1);
        randomized_quick_sort(arr, i + 1, right);
    }
}

void merge(int arr[], int left, int mid, int right){
    int s1 = mid - left + 1;
    int s2 = right - mid;
    int *temp = malloc(sizeof(int) * (s1 + s2));
    int c1 = left;
    int c2 = mid + 1;
    int c3 = 0;
    while(c1 <= mid && c2 <= right){
        if(arr[c1] < arr[c2])
            temp[c3++] = arr[c1++];
        else
            temp[c3++] = arr[c2++];
    }
    while(c1 <= mid)
        temp[c3++] = arr[c1++];
    while(c2 <= right)
        temp[c3++] = arr[c2++];
    for (int i = left; i <= right; i++)
        arr[i] = temp[i - left];
    free(temp);
}

void mergesort(int arr[], int left, int right){
    if(left < right){
        int mid = (left + right) / 2;
        mergesort(arr, left, mid);
        mergesort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int *counting_sort(int arr[], int size, int max){
    int *sorted = malloc(sizeof(int) * size); // sorted array
    int idx = 0; // index for sorted array
    int *counter = calloc(1 + max, sizeof(int)); // counting array
    for (int i = 0; i < size; i++)
        counter[arr[i]]++;
    for(int i = 0; i <= max; i++){
        while(counter[i] > 0){
            sorted[idx++] = i;
            counter[i]--;
        }
    }
    free(counter);
    return sorted;
}

int *counting_sort_by_digit(int arr[], int size, int n){
    int *sorted = malloc(sizeof(int) * size);
    int counter[10] = {0};
    int e = pow(10, n);
    for (int i = 0; i < size; i++){
        int d = (arr[i] / e) % 10; // nth digit of an integer
        counter[d]++;
    }
    for (int i = 1; i < 10; i++)
        counter[i] += counter[i - 1];
    for (int i = size - 1; i >= 0; i--){
        int d = (arr[i] / e) % 10;
        sorted[--counter[d]] = arr[i];
    }
    free(arr);
    return sorted;
}

int *radix_sort(int arr[], int size, int digits){
    int *sorted = malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++)
        sorted[i] = arr[i];
    for(int i = 0; i < digits; i++)
        sorted = counting_sort_by_digit(sorted, size, i);
    return sorted;
}