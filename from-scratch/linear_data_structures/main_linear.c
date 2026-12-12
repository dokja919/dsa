#include "deque.h"
#include "list.h"
#include "queue.h"
#include "stack.h"
#include <stdio.h>

void stack_test(void)
{
    StackElement data;
    Stack *stack = stack_create();
    if (stack == NULL) {
        return;
    }
    for (int i = 1; i <= 10; i++) {
        stack_push(stack, i * 10);
    }
    if (stack_peek(stack, &data)) {
        printf("Top: %d\n", data);
    }
    if (stack_pop(stack, &data)) {
        printf("Pop: %d\n", data);
    }
    if (stack_pop(stack, &data)) {
        printf("Pop: %d\n", data);
    }
    printf("Size: %zu\n", stack_size(stack));

    stack_destroy(stack);
}

void queue_test(void)
{
    QueueElement data;
    Queue *queue = queue_create();
    if (queue == NULL) {
        return;
    }
    queue_enqueue(queue, 10);
    queue_enqueue(queue, 20);
    queue_enqueue(queue, 30);

    if (queue_dequeue(queue, &data)) {
        printf("Dequeue: %d\n", data);
    }

    for (int i = 40; i <= 110; i += 10) {
        queue_enqueue(queue, i);
    }

    if (queue_peek(queue, &data)) {
        printf("Front: %d\n", data);
    }

    if (queue_dequeue(queue, &data)) {
        printf("Dequeue: %d\n", data);
    }

    printf("Size: %zu\n", queue_size(queue));

    queue_destroy(queue);
}

void deque_test(void)
{
    DequeElement data;
    Deque *deque = deque_create();
    if (deque == NULL) {
        return;
    }
    deque_push_back(deque, 10);
    deque_push_back(deque, 20);
    deque_push_front(deque, 5);
    deque_push_front(deque, 1);

    for (int i = 30; i <= 60; i += 10) {
        deque_push_back(deque, i);
    }

    deque_push_front(deque, 0);

    if (deque_front(deque, &data)) {
        printf("Front: %d\n", data);
    }

    if (deque_back(deque, &data)) {
        printf("Back: %d\n", data);
    }

    if (deque_pop_front(deque, &data)) {
        printf("Pop Front: %d\n", data);
    }

    if (deque_pop_back(deque, &data)) {
        printf("Pop Back: %d\n", data);
    }

    printf("Size: %zu\n", deque_size(deque));

    deque_destroy(deque);
}
void list_test(void)
{
    ListElement data;
    ListNodeHandle node = NULL;
    List *list = list_create();
    if (list == NULL) {
        return;
    }
    for (int i = 1; i <= 5; i++) {
        list_insert_at(list, list_size(list), i * 10);
    }
    list_insert_at(list, 0, 5);
    list_insert_at(list, 3, 25);

    list_print(list);

    if (list_get_at(list, 3, &data)) {
        printf("Get [3]: %d\n", data);
    }

    if (list_delete_at(list, 3, &data)) {
        printf("Delete [3]: %d\n", data);
    }

    list_print(list);
    printf("Size: %zu\n", list_size(list));

    node = list_search(list, 20);
    if (node != NULL) {
        list_insert_before(list, node, 15);
        list_get(list, node, &data);
        printf("Found: %d\n", data);
        list_set(list, node, 21);
    }
    list_print(list);

    node = list_search(list, 21);
    if (node != NULL) {
        if (list_delete(list, node, &data)) {
            printf("Deleted: %d\n", data);
            node = NULL;
        }
    }
    list_print(list);

    list_destroy(list);
}
int main(void)
{
    size_t structure_number = 1;

    switch (structure_number) {
    case 0:
        stack_test();
        break;
    case 1:
        queue_test();
        break;
    case 2:
        deque_test();
        break;
    case 3:
        list_test();
        break;
    }
    return 0;
}
