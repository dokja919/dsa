#include "queue.h"
#include <stdbool.h>
#include <stdlib.h>

enum {
    QUEUE_INITIAL_CAPACITY = 8 // 16
};

struct CircularQueue {
    QueueElement *elements;
    size_t capacity;
    size_t front;
    size_t size;
};

Queue *queue_create(void)
{
    Queue *queue = malloc(sizeof(*queue));
    if (queue == NULL) {
        return NULL;
    }
    queue->capacity = QUEUE_INITIAL_CAPACITY;
    queue->elements = malloc(sizeof(*queue->elements) * queue->capacity);
    if (queue->elements == NULL) {
        free(queue);
        return NULL;
    }
    queue->front = 0;
    queue->size = 0;

    return queue;
}
void queue_destroy(Queue *queue)
{
    if (queue == NULL) {
        return;
    }
    free(queue->elements);
    free(queue);
}
bool queue_enqueue(Queue *queue, QueueElement data)
{
    if (queue == NULL) {
        return false;
    }
    if (queue->size >= queue->capacity) {
        size_t new_capacity = queue->capacity * 2;

        QueueElement *new_data = malloc(sizeof(*new_data) * new_capacity);
        if (new_data == NULL) {
            return false;
        }
        for (size_t i = 0; i < queue->size; i++) {
            size_t j = (queue->front + i) % queue->capacity;
            new_data[i] = queue->elements[j];
        }
        free(queue->elements);
        queue->elements = new_data;
        queue->capacity = new_capacity;
        queue->front = 0;
    }
    size_t rear = (queue->front + queue->size) % queue->capacity;
    queue->elements[rear] = data;
    queue->size++;

    return true;
}
bool queue_dequeue(Queue *queue, QueueElement *data)
{
    if (queue_is_empty(queue) || data == NULL) {
        return false;
    }
    *data = queue->elements[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;

    return true;
}
bool queue_peek(Queue *queue, QueueElement *data)
{
    if (queue_is_empty(queue) || data == NULL) {
        return false;
    }
    *data = queue->elements[queue->front];

    return true;
}
size_t queue_size(Queue *queue)
{
    return queue != NULL ? queue->size : 0;
}
bool queue_is_empty(Queue *queue)
{
    return queue == NULL || queue->size == 0;
}
