#include <stdbool.h>
#include <stdlib.h>

typedef struct Set1 Set1;

typedef struct Node1 {
    size_t value;
    Node1* next;
    Set1* set;
} Node1;

struct Set1 {
    Node1* head;
    Node1* tail;
    size_t size;
};

typedef struct DisjointSetLinkedList1 {
    Node1** nodes;
    size_t node_count;
    size_t set_count;
} DisjointSetLinkedList1;

bool ll_init1(DisjointSetLinkedList1* collection, size_t element_count)
{
    if (collection == NULL) {
        return false;
    }
    collection->nodes = NULL;
    collection->node_count = 0;
    collection->set_count = 0;

    if (element_count == 0) {
        return true;
    }
    if (element_count > SIZE_MAX / sizeof(*collection->nodes)) {
        return false;
    }
    collection->nodes = calloc(
        element_count,
        sizeof(*collection->nodes));

    if (collection->nodes == NULL) {
        return false;
    }
    for (size_t i = 0; i < element_count; i++) {

        Node1* node = malloc(sizeof(*node));

        if (node == NULL) {
            disjoint_set_destroy(collection);
            return false;
        }

        Set1* set = malloc(sizeof(*set));

        if (set == NULL) {
            free(node);
            disjoint_set_destroy(collection);
            return false;
        }
        node->value = i;
        node->next = NULL;
        node->set = set;

        set->head = node;
        set->tail = node;
        set->size = 1;

        collection->nodes[i] = node;

        collection->node_count++;
        collection->set_count++;
    }

    return true;
}
void ll_destroy1(DisjointSetLinkedList1* collection)
{
    if (collection == NULL) {
        return;
    }

    if (collection->nodes != NULL) {

        for (size_t i = 0; i < collection->node_count; i++) {

            Node1* node = collection->nodes[i];

            if (node == NULL || node->set == NULL) {
                continue;
            }

            Set1* set = node->set;

            for (
                Node1* member = set->head;
                member != NULL;
                member = member->next) {
                member->set = NULL;
            }

            free(set);
        }
        for (size_t i = 0; i < collection->node_count; i++) {
            free(collection->nodes[i]);
        }
    }
    free(collection->nodes);

    collection->nodes = NULL;
    collection->node_count = 0;
    collection->set_count = 0;
}
Set1* ll_find1(const DisjointSetLinkedList1* collection, size_t value)
{
    if (collection == NULL ||
        collection->nodes == NULL ||
        value >= collection->node_count) {
        return NULL;
    }

    Node1* node = collection->nodes[value];

    if (node == NULL) {
        return NULL;
    }

    return node->set;
}
bool ll_union1(DisjointSetLinkedList1* collection, size_t value_a, size_t value_b)
{
    Set1* set_a;
    Set1* set_b;

    set_a = ll_find1(collection, value_a);
    set_b = ll_find1(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }
    if (set_a == set_b) {
        return true;
    }
    if (set_a->size < set_b->size) {
        Set1* temp = set_a;
        set_a = set_b;
        set_b = temp;
    }
    for (
        Node1* node = set_b->head;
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
bool ll_is_same1(const DisjointSetLinkedList1* collection, size_t value_a,
                 size_t value_b)
{
    Set1* set_a;
    Set1* set_b;

    set_a = ll_find1(collection, value_a);
    set_b = ll_find1(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    return set_a == set_b;
}
size_t ll_size1(const DisjointSetLinkedList1* collection, size_t value)
{
    Set1* set = ll_find1(collection, value);

    if (set == NULL) {
        return 0;
    }

    return set->size;
}
