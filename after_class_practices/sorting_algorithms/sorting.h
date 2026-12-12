#ifndef SORTING1_H
#define SORTING1_H

void swap(int *a, int *b);

void insertion_sort(int arr[], int size);
void bubble_sort(int arr[], int size);

int partition(int arr[], int left, int right);
void quick_sort(int arr[], int left, int right);
int randomized_partition(int arr[], int left, int right);
void randomized_quick_sort(int arr[], int left, int right);

void merge(int arr[], int left, int mid, int right);
void mergesort(int arr[], int left, int right);

int *counting_sort(int arr[], int size, int max);

int *counting_sort_by_digit(int arr[], int size, int n);
int *radix_sort(int arr[], int size, int digits);

#endif