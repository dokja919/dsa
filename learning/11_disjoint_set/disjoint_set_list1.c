#include "disjoint_set_linked_list.h"

#include <stdint.h>
#include <stdlib.h>

struct DisjointSetNode {
    size_t value;
    DisjointSetNode* next;
    DisjointSet* set;
};

// Disjoint Set
struct DisjointSet {
    DisjointSetNode* head;
    DisjointSetNode* tail;
    size_t size;
};

// Disjoint Set Collection
struct DisjointSetCollection {
    DisjointSetNode** nodes;
    size_t node_count;
    size_t set_count;
};

// Initialization
bool disjoint_set_init(DisjointSetCollection* collection, size_t element_count)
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

    // Check allocation size overflow
    if (element_count > SIZE_MAX / sizeof(*collection->nodes)) {
        return false;
    }

    // Allocate node pointer array
    collection->nodes = calloc(
        element_count,
        sizeof(*collection->nodes));

    if (collection->nodes == NULL) {
        return false;
    }

    // Create singleton sets
    for (size_t i = 0; i < element_count; i++) {

        DisjointSetNode* node = malloc(sizeof(*node));

        if (node == NULL) {
            disjoint_set_destroy(collection);
            return false;
        }

        DisjointSet* set = malloc(sizeof(*set));

        if (set == NULL) {
            free(node);
            disjoint_set_destroy(collection);
            return false;
        }

        // Initialize node
        node->value = i;
        node->next = NULL;
        node->set = set;

        // Initialize set
        set->head = node;
        set->tail = node;
        set->size = 1;

        // Register node
        collection->nodes[i] = node;

        collection->node_count++;
        collection->set_count++;
    }

    return true;
}

// Destruction
void disjoint_set_destroy(
    DisjointSetCollection* collection)
{
    if (collection == NULL) {
        return;
    }

    if (collection->nodes != NULL) {

        // Free each existing set exactly once
        for (size_t i = 0; i < collection->node_count; i++) {

            DisjointSetNode* node = collection->nodes[i];

            if (node == NULL || node->set == NULL) {
                continue;
            }

            DisjointSet* set = node->set;

            // Invalidate set pointers of all its members
            for (
                DisjointSetNode* member = set->head;
                member != NULL;
                member = member->next) {
                member->set = NULL;
            }

            free(set);
        }

        // Free all nodes
        for (size_t i = 0; i < collection->node_count; i++) {
            free(collection->nodes[i]);
        }
    }

    // Free node pointer array
    free(collection->nodes);

    collection->nodes = NULL;
    collection->node_count = 0;
    collection->set_count = 0;
}

// Find
DisjointSet* disjoint_set_find(
    const DisjointSetCollection* collection,
    size_t value)
{
    if (collection == NULL ||
        collection->nodes == NULL ||
        value >= collection->node_count) {
        return NULL;
    }

    DisjointSetNode* node = collection->nodes[value];

    if (node == NULL) {
        return NULL;
    }

    return node->set;
}

// Union
bool disjoint_set_union(
    DisjointSetCollection* collection,
    size_t value_a,
    size_t value_b)
{
    DisjointSet* set_a;
    DisjointSet* set_b;

    set_a = disjoint_set_find(collection, value_a);
    set_b = disjoint_set_find(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    // Already in the same set
    if (set_a == set_b) {
        return true;
    }

    // Weighted Union:
    // Always merge the smaller set into the larger set
    if (set_a->size < set_b->size) {
        DisjointSet* temp = set_a;
        set_a = set_b;
        set_b = temp;
    }

    // Update the set pointer of every node in the smaller set
    for (
        DisjointSetNode* node = set_b->head;
        node != NULL;
        node = node->next) {
        node->set = set_a;
    }

    // Connect the two linked lists
    set_a->tail->next = set_b->head;
    set_a->tail = set_b->tail;

    // Update set size
    set_a->size += set_b->size;

    // Destroy the absorbed set
    free(set_b);

    // Update collection
    collection->set_count--;

    return true;
}

// Same
bool disjoint_set_is_same(
    const DisjointSetCollection* collection,
    size_t value_a,
    size_t value_b)
{
    DisjointSet* set_a;
    DisjointSet* set_b;

    set_a = disjoint_set_find(collection, value_a);
    set_b = disjoint_set_find(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    return set_a == set_b;
}

// Get Set Size
size_t disjoint_set_get_size(
    const DisjointSetCollection* collection,
    size_t value)
{
    DisjointSet* set = disjoint_set_find(collection, value);

    if (set == NULL) {
        return 0;
    }

    return set->size;
}
