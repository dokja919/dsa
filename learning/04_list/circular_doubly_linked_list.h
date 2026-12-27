#ifndef CIRCULAR_DOUBLY_LINKED_LIST_H
#define CIRCULAR_DOUBLY_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int CDLItem;
typedef struct CDLNode* CDLNodeHandle;
typedef struct CircularDoublyLinkedList CDLList;

CDLList* cdl_create(void);

bool cdl_insert_before_node(CDLList* list, CDLNodeHandle handle, CDLItem data);
bool cdl_insert_before(CDLList* list, CDLItem target_value, CDLItem data);
bool cdl_delete_node(CDLList* list, CDLNodeHandle handle, CDLItem* data_out);
bool cdl_delete(CDLList* list, CDLItem value, CDLItem* data_out);
bool cdl_search(CDLList* list, int value, CDLNodeHandle* handle_out, CDLItem* data_out);
bool cdl_get(CDLList* list, CDLNodeHandle handle, CDLItem* data_out);
bool cdl_set(CDLNodeHandle handle, CDLItem data);

size_t cdl_size(CDLList* list);
void cdl_print(CDLList* list);
void cdl_destroy(CDLList* list);

#endif
