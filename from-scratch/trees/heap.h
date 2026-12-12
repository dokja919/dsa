#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int priority;
} HeapElement;
typedef struct BinaryHeap PriorityQueue;

PriorityQueue* heap_create(void);

void heap_destroy(PriorityQueue* heap);
bool heap_push(PriorityQueue* heap, HeapElement data);
bool heap_peek(PriorityQueue* heap, HeapElement* out_data);
bool heap_pop(PriorityQueue* heap, HeapElement* out_data);
bool heap_is_empty(PriorityQueue* heap);
size_t heap_size(PriorityQueue* heap);

#endif