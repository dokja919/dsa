#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int ListElement;
typedef struct ListNode* ListNodeHandle;
typedef struct CircularDoublyLinkedList List;

List* list_create(void);
void list_destroy(List* list);
bool list_insert_at(List* list, size_t index, ListElement data);
bool list_delete_at(List* list, size_t index, ListElement* data);
bool list_get_at(List* list, size_t index, ListElement* data);

bool list_insert_before(List* list, ListNodeHandle next, ListElement data);
ListNodeHandle list_search(List* list, ListElement data);
bool list_delete(List* list, ListNodeHandle target, ListElement* data);
bool list_get(List* list, ListNodeHandle node, ListElement* data);
bool list_set(List* list, ListNodeHandle node, ListElement data);
size_t list_size(List* list);
void list_print(List* list);

#endif