#include "deque.h"
#include <stdbool.h>
#include <stdlib.h>

enum {
    DEQUE_INITIAL_CAPACITY = 8 // 16
};

struct CircularDeque {
    DequeElement *elements;
    size_t capacity;
    size_t front;
    size_t size;
};

Deque *deque_create(void)
{
    Deque *deque = malloc(sizeof(*deque));
    if (deque == NULL) {
        return NULL;
    }
    deque->capacity = DEQUE_INITIAL_CAPACITY;
    deque->elements = malloc(sizeof(*deque->elements) * deque->capacity);
    if (deque->elements == NULL) {
        free(deque);
        return NULL;
    }
    deque->front = 0;
    deque->size = 0;

    return deque;
}
void deque_destroy(Deque *deque)
{
    if (deque == NULL) {
        return;
    }
    free(deque->elements);
    free(deque);
}
static bool ensure_capacity(Deque *deque)
{
    size_t new_capacity = deque->capacity * 2;

    DequeElement *new_data = malloc(sizeof(*new_data) * new_capacity);
    if (new_data == NULL) {
        return false;
    }
    for (size_t i = 0; i < deque->capacity; i++) {
        size_t j = (deque->front + i) % deque->capacity;
        new_data[i] = deque->elements[j];
    }
    free(deque->elements);
    deque->elements = new_data;
    deque->capacity = new_capacity;
    deque->front = 0;

    return true;
}
bool deque_push_back(Deque *deque, DequeElement data)
{
    if (deque == NULL) {
        return false;
    }
    if (deque->size >= deque->capacity) {
        if (ensure_capacity(deque) == false) {
            return false;
        }
    }
    size_t back = (deque->front + deque->size) % deque->capacity;
    deque->elements[back] = data;
    deque->size++;

    return true;
}
bool deque_push_front(Deque *deque, DequeElement data)
{
    if (deque == NULL) {
        return false;
    }
    if (deque->size >= deque->capacity) {
        if (ensure_capacity(deque) == false) {
            return false;
        }
    }
    deque->front = (deque->capacity + deque->front - 1) % deque->capacity;
    deque->elements[deque->front] = data;
    deque->size++;

    return true;
}
bool deque_pop_back(Deque *deque, DequeElement *data)
{
    if (deque_is_empty(deque) || data == NULL) {
        return false;
    }
    size_t back = (deque->front + deque->size - 1) % deque->capacity;
    *data = deque->elements[back];
    deque->size--;

    return true;
}
bool deque_pop_front(Deque *deque, DequeElement *data)
{
    if (deque_is_empty(deque) || data == NULL) {
        return false;
    }
    *data = deque->elements[deque->front];
    deque->front = (deque->front + 1) % deque->capacity;
    deque->size--;

    return true;
}
bool deque_front(Deque *deque, DequeElement *data)
{
    if (deque_is_empty(deque) || data == NULL) {
        return false;
    }
    *data = deque->elements[deque->front];

    return true;
}
bool deque_back(Deque *deque, DequeElement *data)
{
    if (deque_is_empty(deque) || data == NULL) {
        return false;
    }
    size_t back = (deque->front + deque->size - 1) % deque->capacity;
    *data = deque->elements[back];

    return true;
}
bool deque_is_empty(Deque *deque)
{
    return deque == NULL || deque->size == 0;
}
size_t deque_size(Deque *deque)
{
    return deque != NULL ? deque->size : 0;
}
