#include "binary_heap.h"
#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 8 // 16

struct BinaryHeap {
    BItem* items;
    size_t capacity;
    size_t size;
};

BPriorityQueue* b_create(void)
{
    BPriorityQueue* pq = calloc(1, sizeof(*pq));
    if (pq == NULL) {
        return NULL;
    }
    pq->capacity = INITIAL_CAPACITY;
    pq->items = calloc(pq->capacity, sizeof(BItem));
    if (pq->items == NULL) {
        free(pq);
        return NULL;
    }
    return pq;
}
void b_destroy(BPriorityQueue* pq)
{
    if (pq == NULL) {
        return;
    }
    free(pq->items);
    free(pq);
}
static bool ensure_capacity(BPriorityQueue* pq)
{
    if (pq == NULL) {
        return false;
    }
    if (pq->size < pq->capacity) {
        return true;
    }
    size_t new_capacity = pq->capacity * 2;

    BItem* new_items = realloc(pq->items, sizeof(*new_items) * new_capacity);
    if (new_items == NULL) {
        return false;
    }
    pq->items = new_items;
    pq->capacity = new_capacity;

    return true;
}
bool b_push(BPriorityQueue* pq, BItem data)
{
    if (pq == NULL) {
        return false;
    }
    if (ensure_capacity(pq) == false) {
        return false;
    }
    size_t index = pq->size;

    while (index > 0) {
        size_t parent = (index - 1) / 2;

        if (data.priority <= pq->items[parent].priority) {
            break;
        }
        pq->items[index] = pq->items[parent];
        index = parent;
    }
    pq->items[index] = data;
    pq->size++;

    return true;
}
bool b_peek(BPriorityQueue* pq, BItem* data_out)
{
    if (pq == NULL || pq->size == 0) {
        return false;
    }
    *data_out = pq->items[0];

    return true;
}
static void heapify(BPriorityQueue* pq, size_t parent)
{
    size_t left = 2 * parent + 1;
    if (left >= pq->size) {
        return;
    }
    size_t right = left + 1;
    size_t higher = left;

    if (right < pq->size && pq->items[right].priority > pq->items[left].priority) {
        higher = right;
    }
    if (pq->items[parent].priority >= pq->items[higher].priority) {
        return;
    }
    BItem temp = pq->items[parent];
    pq->items[parent] = pq->items[higher];
    pq->items[higher] = temp;

    heapify(pq, higher);
}
bool b_pop(BPriorityQueue* pq, BItem* data_out)
{
    if (pq == NULL || pq->size == 0) {
        return false;
    }
    if (data_out != NULL) {
        *data_out = pq->items[0];
    }
    pq->size--;

    if (pq->size > 0) {
        pq->items[0] = pq->items[pq->size];
        heapify(pq, 0);
    }
    return true;
}
bool b_is_empty(BPriorityQueue* pq)
{
    return pq == NULL || pq->size == 0;
}
size_t b_size(BPriorityQueue* pq)
{
    return pq ? pq->size : 0;
}