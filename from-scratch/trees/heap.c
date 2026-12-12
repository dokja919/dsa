#include "heap.h"
#include <stddef.h>
#include <stdlib.h>

enum {
    INITIAL_CAPACITY = 8 // 16
};

struct BinaryHeap {
    HeapElement* elements;
    size_t capacity;
    size_t size;
};

PriorityQueue* heap_create(void)
{
    PriorityQueue* heap = malloc(sizeof(*heap));
    if (heap == NULL) {
        return NULL;
    }
    heap->capacity = INITIAL_CAPACITY;
    heap->elements = malloc(sizeof(*heap->elements) * heap->capacity);
    if (heap->elements == NULL) {
        free(heap);
        return NULL;
    }
    heap->size = 0;

    return heap;
}
void heap_destroy(PriorityQueue* heap)
{
    if (heap == NULL) {
        return;
    }
    free(heap->elements);
    free(heap);
}
bool heap_push(PriorityQueue* heap, HeapElement data)
{
    if (heap == NULL) {
        return false;
    }
    if (heap->size >= heap->capacity) {
        size_t new_capacity = heap->capacity * 2;

        HeapElement* new_data = realloc(heap->elements, sizeof(*new_data) * new_capacity);
        if (new_data == NULL) {
            return false;
        }
        heap->elements = new_data;
        heap->capacity = new_capacity;
    }
    size_t index = heap->size;

    while (index > 0) {
        size_t parent = (index - 1) / 2;

        if (data.priority <= heap->elements[parent].priority) {
            break;
        }
        heap->elements[index] = heap->elements[parent];
        index = parent;
    }
    heap->elements[index] = data;
    heap->size++;

    return true;
}
bool heap_peek(PriorityQueue* heap, HeapElement* out_data)
{
    if (heap == NULL || heap->size == 0) {
        return false;
    }
    *out_data = heap->elements[0];

    return true;
}
static void heapify(PriorityQueue* heap, size_t parent)
{
    size_t left = 2 * parent + 1;
    if (left >= heap->size) {
        return;
    }
    size_t right = left + 1;
    size_t higher = left;

    if (right < heap->size && heap->elements[right].priority > heap->elements[left].priority) {
        higher = right;
    }
    if (heap->elements[parent].priority >= heap->elements[higher].priority) {
        return;
    }
    HeapElement temp = heap->elements[parent];
    heap->elements[parent] = heap->elements[higher];
    heap->elements[higher] = temp;

    heapify(heap, higher);
}
bool heap_pop(PriorityQueue* heap, HeapElement* out_data)
{
    if (heap == NULL || heap->size == 0) {
        return false;
    }
    if (out_data != NULL) {
        *out_data = heap->elements[0];
    }
    heap->size--;
    if (heap->size > 0) {
        heap->elements[0] = heap->elements[heap->size];
        heapify(heap, 0);
    }
    return true;
}
bool heap_is_empty(PriorityQueue* heap)
{
    return heap == NULL || heap->size == 0;
}
size_t heap_size(PriorityQueue* heap)
{
    return heap != NULL ? heap->size : 0;
}
