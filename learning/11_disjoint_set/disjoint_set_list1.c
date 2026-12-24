#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct LinkedListSet1 LinkedListSet1;

typedef struct Node1 {
    size_t data;
    struct Node1* next;
    LinkedListSet1* set;
} Node1;

struct LinkedListSet1 {
    Node1* head;
    Node1* tail;
    size_t size;
};

typedef struct DisjointSetLinkedList1 {
    Node1** nodes;
    size_t capacity;
    size_t node_count;
    size_t set_count;
} DisjointSetLinkedList1;

bool ll_init1(DisjointSetLinkedList1* collection, size_t element_count)
{
    if (collection == NULL) {
        return false;
    }

    collection->nodes = NULL;
    collection->capacity = 0;
    collection->node_count = 0;
    collection->set_count = 0;

    if (element_count == 0) {
        return true;
    }

    if (element_count > SIZE_MAX / sizeof(*collection->nodes)) {
        return false;
    }

    collection->nodes = calloc(element_count, sizeof(*collection->nodes));
    if (collection->nodes == NULL) {
        return false;
    }

    collection->capacity = element_count;

    for (size_t i = 0; i < element_count; i++) {
        if (!ll_make_set1(collection, i)) {
            ll_destroy1(collection);
            return false;
        }
    }

    return true;
}

void ll_destroy1(DisjointSetLinkedList1* collection)
{
    if (collection == NULL) {
        return;
    }

    if (collection->nodes != NULL) {
        /* 각 집합은 한 번만 해제한다. */
        for (size_t i = 0; i < collection->capacity; i++) {
            Node1* node = collection->nodes[i];

            if (node == NULL || node->set == NULL) {
                continue;
            }

            LinkedListSet1* set = node->set;
            for (Node1* member = set->head;
                 member != NULL;
                 member = member->next) {
                member->set = NULL;
            }

            free(set);
        }

        for (size_t i = 0; i < collection->capacity; i++) {
            free(collection->nodes[i]);
        }
    }

    free(collection->nodes);

    collection->nodes = NULL;
    collection->capacity = 0;
    collection->node_count = 0;
    collection->set_count = 0;
}

bool ll_union1(DisjointSetLinkedList1* collection, size_t value_a, size_t value_b)
{
    LinkedListSet1* set_a = ll_find1(collection, value_a);
    LinkedListSet1* set_b = ll_find1(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    if (set_a == set_b) {
        return true;
    }

    if (set_a->size < set_b->size) {
        LinkedListSet1* temp = set_a;
        set_a = set_b;
        set_b = temp;
    }

    for (Node1* node = set_b->head;
         node != NULL;
         node = node->next) {
        node->set = set_a;
    }

    set_a->tail->next = set_b->head;
    set_a->tail = set_b->tail;
    set_a->size += set_b->size;

    free(set_b);
    collection->set_count--;

    return true;
}

bool ll_is_same1(const DisjointSetLinkedList1* collection,
                 size_t value_a,
                 size_t value_b)
{
    LinkedListSet1* set_a = ll_find1(collection, value_a);
    LinkedListSet1* set_b = ll_find1(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    return set_a == set_b;
}

size_t ll_size1(const DisjointSetLinkedList1* collection, size_t value)
{
    LinkedListSet1* set = ll_find1(collection, value);
    return set == NULL ? 0 : set->size;
}
