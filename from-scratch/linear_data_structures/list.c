#include "list.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode {
    ListElement data;
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

struct CircularDoublyLinkedList {
    ListNode *sentinel;
    size_t size;
};

static ListNode *node_create(ListElement data)
{
    ListNode *new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    return new_node;
}
List *list_create(void)
{
    List *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    list->sentinel = node_create(0);
    if (list->sentinel == NULL) {
        free(list);
        return NULL;
    }
    list->sentinel->next = list->sentinel;
    list->sentinel->prev = list->sentinel;
    list->size = 0;

    return list;
}
void list_destroy(List *list)
{
    if (list == NULL) {
        return;
    }
    ListNode *current = list->sentinel->next;
    while (current != list->sentinel) {
        ListNode *next_node = current->next;
        free(current);
        current = next_node;
    }
    free(list->sentinel);
    free(list);
}
static bool node_valid(List *list, ListNodeHandle next)
{
    return list != NULL && next != NULL && next != list->sentinel;
}
bool list_insert_before(List *list, ListNodeHandle next, ListElement data)
{
    if (node_valid(list, next) == false) {
        return false;
    }
    ListNode *new_node = node_create(data);
    if (new_node == NULL) {
        return false;
    }
    new_node->next = next;
    new_node->prev = next->prev;
    next->prev->next = new_node;
    next->prev = new_node;
    list->size++;

    return true;
}
bool list_delete(List *list, ListNodeHandle target, ListElement *data)
{
    if (node_valid(list, target) == false || data == NULL) {
        return false;
    }
    *data = target->data;
    target->prev->next = target->next;
    target->next->prev = target->prev;

    free(target);
    list->size--;

    return true;
}
bool list_get(List *list, ListNodeHandle node, ListElement *data)
{
    if (node_valid(list, node) == false || data == NULL) {
        return false;
    }
    *data = node->data;

    return true;
}
bool list_set(List *list, ListNodeHandle node, ListElement data)
{
    if (node_valid(list, node) == false) {
        return false;
    }
    node->data = data;

    return true;
}
ListNodeHandle list_search(List *list, ListElement data)
{
    if (list == NULL) {
        return NULL;
    }
    for (ListNode *target = list->sentinel->next; target != list->sentinel; target = target->next) {
        if (target->data == data) {
            return target;
        }
    }
    return NULL;
}
static ListNode *node_at(List *list, size_t index)
{
    ListNode *target = NULL;
    if (index < list->size / 2) {
        target = list->sentinel->next;

        for (size_t i = 0; i < index; i++) {
            target = target->next;
        }
    } else {
        target = list->sentinel;

        for (size_t i = list->size; i > index; i--) {
            target = target->prev;
        }
    }
    return target;
}
bool list_insert_at(List *list, size_t index, ListElement data)
{
    if (list == NULL || index > list->size) {
        return false;
    }
    ListNode *new_node = node_create(data);
    if (new_node == NULL) {
        return false;
    }
    ListNode *next = node_at(list, index);

    next->prev->next = new_node;
    new_node->prev = next->prev;

    new_node->next = next;
    next->prev = new_node;

    list->size++;

    return true;
}
bool list_delete_at(List *list, size_t index, ListElement *data)
{
    if (list == NULL || index >= list->size || data == NULL) {
        return false;
    }
    ListNode *target = node_at(list, index);

    target->next->prev = target->prev;
    target->prev->next = target->next;

    *data = target->data;
    free(target);
    list->size--;

    return true;
}
bool list_get_at(List *list, size_t index, ListElement *data)
{
    if (list == NULL || index >= list->size || data == NULL) {
        return false;
    }
    *data = node_at(list, index)->data;

    return true;
}
size_t list_size(List *list)
{
    return list != NULL ? list->size : 0;
}
void list_print(List *list)
{
    if (list == NULL) {
        return;
    }
    ListNode *current = list->sentinel->next;
    while (current != list->sentinel) {
        printf("<- %d ->", current->data);
        current = current->next;
    }
    printf("<- head\n");
}
