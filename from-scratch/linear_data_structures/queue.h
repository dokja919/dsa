#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

typedef int QueueElement;
typedef struct CircularQueue Queue;

Queue *queue_create(void);
void queue_destroy(Queue *queue);
bool queue_enqueue(Queue *queue, QueueElement data);
bool queue_dequeue(Queue *queue, QueueElement *data);
bool queue_peek(Queue *queue, QueueElement *data);
size_t queue_size(Queue *queue);
bool queue_is_empty(Queue *queue);

#endif