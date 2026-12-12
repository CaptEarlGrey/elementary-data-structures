#ifndef QUICK_SORT_H
#define QUICK_SORT_H

void swap(int* a, int* b);
int partition(int arr[], int beginIdx, int endIdx);
void quick_sort(int arr[], int beginIdx, int endIdx);

int randomized_partition(int arr[], int beginIdx, int endIdx);
void randomized_quick_sort(int arr[], int beginIdx, int endIdx);

void counting_sort(int arr[], int len, int max);
void counting_sort_by_digit(int arr[], int len, int exp);

void radix_sort(int arr[], int len, int digits);
void bucket_sort(float arr[], int len);

void merge(int arr[], int left, int mid, int right);
void merge_sort(int arr[], int left, int right);

#endif