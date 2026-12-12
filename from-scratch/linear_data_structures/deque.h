#ifndef DEQUE_H
#define DEQUE_H

#include <stdbool.h>
#include <stddef.h>

typedef int DequeElement;
typedef struct CircularDeque Deque;

Deque *deque_create(void);
void deque_destroy(Deque *deque);
bool deque_push_back(Deque *deque, DequeElement data);
bool deque_push_front(Deque *deque, DequeElement data);
bool deque_pop_back(Deque *deque, DequeElement *data);
bool deque_pop_front(Deque *deque, DequeElement *data);
bool deque_front(Deque *deque, DequeElement *data);
bool deque_back(Deque *deque, DequeElement *data);
bool deque_is_empty(Deque *deque);
size_t deque_size(Deque *deque);

#endif