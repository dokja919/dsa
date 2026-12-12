#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
void insertion_sort(int array[], size_t n)
{
    if (array == NULL || n <= 1) {
        return;
    }
    for (size_t i = 1; i < n; i++) {
        int key = array[i];
        size_t j = i;
        while (j > 0 && key < array[j - 1]) {
            array[j] = array[j - 1];
            j--;
        }
        array[j] = key;
    }
}
void merge(int array[], int buffer[], size_t low, size_t mid, size_t high)
{
    size_t i = low;
    size_t j = mid;
    size_t k = low;

    while (i < mid && j < high) {
        if (array[i] <= array[j]) {
            buffer[k++] = array[i++];
        } else {
            buffer[k++] = array[j++];
        }
    }
    while (i < mid) {
        buffer[k++] = array[i++];
    }
    while (j < high) {
        buffer[k++] = array[j++];
    }
    for (size_t i = low; i < high; i++) {
        array[i] = buffer[i];
    }
}
void merge_sort_recursive(int array[], int buffer[], size_t low, size_t high)
{
    if (high - low <= 1) {
        return;
    }
    size_t mid = low + (high - low) / 2;

    merge_sort_recursive(array, buffer, low, mid);
    merge_sort_recursive(array, buffer, mid, high);
    merge(array, buffer, low, mid, high);
}
void merge_sort(int array[], size_t n)
{
    if (array == NULL || n <= 1) {
        return;
    }
    int* buffer = malloc(n * sizeof(*buffer));
    if (buffer == NULL) {
        return;
    }
    merge_sort_recursive(array, buffer, 0, n);
    free(buffer);
}
size_t partition(int array[], size_t low, size_t high)
{
    int pivot = array[low];
    size_t i = low;
    size_t j = high;
    do {
        do {
            i++;
        } while (i < j - 1 && array[i] < pivot);

        do {
            j--;
        } while (array[j] > pivot);

        if (i >= j) {
            break;
        }
        swap(&array[i], &array[j]);

    } while (i < j);

    swap(&array[low], &array[j]);

    return j;
}
void quick_sort(int array[], size_t low, size_t high)
{
    if (array == NULL || high - low <= 1) {
        return;
    }
    size_t mid = partition(array, low, high);
    quick_sort(array, low, mid);
    quick_sort(array, mid + 1, high);
}
void heapify(int array[], size_t n, size_t parent)
{
    size_t left = 2 * parent + 1;
    if (left >= n) {
        return;
    }
    size_t right = left + 1;
    size_t higher = left;

    if (right < n && array[right] > array[left]) {
        higher = right;
    }
    if (array[parent] >= array[higher]) {
        return;
    }
    swap(&array[higher], &array[parent]);

    heapify(array, n, higher);
}
void heap_sort(int array[], size_t n)
{
    if (array == NULL || n <= 1) {
        return;
    }
    for (size_t i = n / 2; i > 0;) {
        i--;
        heapify(array, n, i);
    }
    for (size_t rear = n - 1; rear > 0; rear--) {
        swap(&array[0], &array[rear]);
        heapify(array, rear, 0);
    }
}
bool get_highest(int array[], size_t n, int* highest)
{
    if (highest == NULL) {
        return false;
    }
    *highest = array[0];
    for (size_t i = 0; i < n; i++) {
        if (array[i] > *highest) {
            *highest = array[i];
        }
    }
    return true;
}
void counting_sort(int array[], size_t n)
{
    if (array == NULL || n <= 1) {
        return;
    }
    int highest;
    if (get_highest(array, n, &highest) == false) {
        return;
    }
    size_t range = (size_t)highest + 1;

    size_t* counts = calloc(range, sizeof(*counts));
    int* output = malloc(n * sizeof(*output));
    if (counts == NULL || output == NULL) {
        free(counts);
        free(output);
        return;
    }
    for (size_t i = 0; i < n; i++) {
        counts[array[i]]++;
    }
    for (size_t i = 1; i < range; i++) {
        counts[i] += counts[i - 1];
    }
    for (size_t i = n; i > 0;) {
        i--;
        int value = array[i];
        size_t index = --counts[value];
        output[index] = value;
    }
    for (size_t i = 0; i < n; i++) {
        array[i] = output[i];
    }
    free(counts);
    free(output);
}
void print_array(int array[], size_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}
int main(void)
{
    int values[] = { 11, 13, 7, 12, 16, 9, 24, 5, 10, 3 };
    // int values[] = {3, 1, 2};
    size_t n = sizeof(values) / sizeof(*values);

    size_t sort_number = 1;

    switch (sort_number) {
    case 0:
        insertion_sort(values, n);
        break;
    case 1:
        merge_sort(values, n);
        break;
    case 2:
        quick_sort(values, 0, n);
        break;
    case 3:
        heap_sort(values, n);
        break;
    case 4:
        counting_sort(values, n);
        break;
    }
    print_array(values, n);

    return 0;
}