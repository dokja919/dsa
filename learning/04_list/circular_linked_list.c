#include "circular_doubly_linked_list.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct CDLNode {
    CDLItem data;
    struct CDLNode* next;
    struct CDLNode* prev;
} CDLNode;

struct CircularDoublyLinkedList {
    CDLNode* sentinel;
    size_t size;
};

static CDLNode* node_create(CDLItem data)
{
    CDLNode* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    return new_node;
}
CDLList* cdl_create(void)
{
    CDLList* list = calloc(1, sizeof(*list));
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

    return list;
}
bool cdl_insert_before_node(CDLList* list, CDLNodeHandle next_node, CDLItem data)
{
    if (list == NULL || next_node == NULL || next_node == list->sentinel) {
        return false;
    }
    CDLNode* new_node = node_create(data);
    if (new_node == NULL) {
        return false;
    }
    insert_node_before(list, next_node, new_node);

    return true;
}
static CDLNode* search_node(CDLList* list, int key)
{
    if (list == NULL) {
        return NULL;
    }
    for (CDLNode* current = list->sentinel->next;
         current != list->sentinel;
         current = current->next) {
        if (current->data == key) {
            return current;
        }
    }
    return NULL;
}
bool cdl_insert_before(CDLList* list, CDLItem next_data, CDLItem data)
{
    if (list == NULL) {
        return false;
    }
    CDLNode* target = search_node(list, next_data);

    return cdl_insert_before_node(list, target, data);
}
bool cdl_delete_node(CDLList* list, CDLNodeHandle target, CDLItem* data_out)
{
    if (list == NULL || target == NULL || target == list->sentinel) {
        return false;
    }
    if (data_out != NULL) {
        *data_out = target->data;
    }
    target->prev->next = target->next;
    target->next->prev = target->prev;

    free(target);
    list->size--;

    return true;
}
bool cdl_delete(CDLList* list, int key, CDLItem* data_out)
{
    if (list == NULL) {
        return false;
    }
    CDLNode* target = search_node(list, key);

    return cdl_delete_node(list, target, data_out);
}
bool cdl_get(CDLList* list, CDLNodeHandle handle, CDLItem* data_out)
{
    if (list == NULL || handle == NULL ||
        handle == list->sentinel || data_out == NULL) {
        return false;
    }
    *data_out = handle->data;

    return true;
}
bool cdl_set(CDLNodeHandle handle, CDLItem data)
{
    if (handle == NULL) {
        return false;
    }
    handle->data = data;

    return true;
}
bool cdl_search(CDLList* list, int key, CDLNodeHandle* handle_out, CDLItem* data_out)
{
    if (handle_out != NULL) {
        *handle_out = NULL;
    }
    if (list == NULL) {
        return false;
    }
    for (CDLNode* target = list->sentinel->next; target != list->sentinel; target = target->next) {
        if (target->data == key) {

            if (handle_out != NULL) {
                *handle_out = target;
            }
            if (data_out != NULL) {
                *data_out = target->data;
            }
            return true;
        }
    }
    return false;
}
size_t cdl_size(CDLList* list)
{
    return list != NULL ? list->size : 0;
}
void cdl_print(CDLList* list)
{
    if (list == NULL) {
        return;
    }
    CDLNode* current = list->sentinel->next;
    while (current != list->sentinel) {
        printf("<- %d ->", current->data);
        current = current->next;
    }
    printf("<- head\n");
}
void cdl_destroy(CDLList* list)
{
    if (list == NULL) {
        return;
    }
    CDLNode* current = list->sentinel->next;
    while (current != list->sentinel) {
        CDLNode* next_node = current->next;
        free(current);
        current = next_node;
    }
    free(list->sentinel);
    free(list);
}