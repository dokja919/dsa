#include "s_c_hash_table.h"
#include <stdlib.h>

#define SC_THRESHOLD 0.75

enum {
    SC_INITIAL_CAPACITY = 16
};

typedef struct SCNode {
    Item data;
    struct SCNode* prev;
    struct SCNode* next;
} SCNode;

struct SeparateChainingHashTable {
    SCNode** buckets;
    size_t capacity;
    size_t size;
    double threshold;
};
SCUnorderedSet* sc_create(void)
{
    SCUnorderedSet* set = calloc(1, sizeof(*set));
    if (set == NULL) {
        return NULL;
    }
    set->buckets = calloc(SC_INITIAL_CAPACITY, sizeof(*set->buckets));
    if (set->buckets == NULL) {
        free(set);
        return NULL;
    }
    set->capacity = SC_INITIAL_CAPACITY;
    set->threshold = SC_THRESHOLD;

    return set;
}
void sc_destroy(SCUnorderedSet* set)
{
    if (set == NULL) {
        return;
    }
    for (size_t i = 0; i < set->capacity; i++) {
        SCNode* current = set->buckets[i];

        while (current != NULL) {
            SCNode* next = current->next;
            free(current);
            current = next;
        }
    }
    free(set->buckets);
    free(set);
}
static SCNode* node_create(Item data)
{
    SCNode* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    return new_node;
}
static size_t sc_hash(int key, size_t capacity)
{
    return (size_t)key % capacity;
}
static bool ensure_capacity(SCUnorderedSet* set)
{
    if (set == NULL) {
        return false;
    }
    double load_factor = (double)set->size / (double)set->capacity;
    if (load_factor < set->threshold) {
        return true;
    }
    size_t new_capacity = set->capacity * 2;

    SCNode** new_buckets = calloc(new_capacity, sizeof(*new_buckets));
    if (new_buckets == NULL) {
        return false;
    }
    for (size_t i = 0; i < set->capacity; i++) {
        SCNode* current = set->buckets[i];

        while (current != NULL) {
            SCNode* next = current->next;
            size_t index = sc_hash(current->data.key, new_capacity);

            current->prev = NULL;
            current->next = new_buckets[index];

            if (new_buckets[index] != NULL) {
                new_buckets[index]->prev = current;
            }
            new_buckets[index] = current;
            current = next;
        }
    }
    free(set->buckets);
    set->buckets = new_buckets;
    set->capacity = new_capacity;

    return true;
}
bool sc_insert(SCUnorderedSet* set, Item data)
{
    if (set == NULL) {
        return false;
    }
    size_t index = sc_hash(data.key, set->capacity);
    SCNode* current = set->buckets[index];

    while (current != NULL) {

        if (current->data.key == data.key) {
            current->data = data;
            return true;
        }
        current = current->next;
    }
    SCNode* new_node = node_create(data);
    if (new_node == NULL) {
        return false;
    }
    if (ensure_capacity(set) == false) {
        free(new_node);
        return false;
    }
    index = sc_hash(data.key, set->capacity);

    new_node->next = set->buckets[index];
    if (set->buckets[index] != NULL) {
        set->buckets[index]->prev = new_node;
    }
    set->buckets[index] = new_node;
    set->size++;

    return true;
}
bool sc_search(SCUnorderedSet* set, int key, SCIter* iter_out, Item* data_out)
{
    if (iter_out != NULL) {
        *iter_out = NULL;
    }
    if (set == NULL) {
        return false;
    }
    size_t index = sc_hash(key, set->capacity);
    SCNode* current = set->buckets[index];

    while (current != NULL) {

        if (current->data.key == key) {

            if (iter_out != NULL) {
                *iter_out = current;
            }
            if (data_out != NULL) {
                *data_out = current->data;
            }
            return true;
        }
        current = current->next;
    }
    return false;
}
bool sc_delete(SCUnorderedSet* set, int key, Item* data_out)
{
    if (set == NULL) {
        return false;
    }
    size_t index = sc_hash(key, set->capacity);
    SCNode* target = set->buckets[index];

    while (target != NULL) {

        if (target->data.key == key) {

            if (data_out != NULL) {
                *data_out = target->data;
            }
            if (target->prev == NULL) {
                set->buckets[index] = target->next;
            } else {
                target->prev->next = target->next;
            }
            if (target->next != NULL) {
                target->next->prev = target->prev;
            }
            free(target);
            set->size--;

            return true;
        }
        target = target->next;
    }
    return false;
}
bool sc_delete_iter(SCUnorderedSet* set, SCIter target, Item* data_out)
{
    if (set == NULL || target == NULL) {
        return false;
    }
    size_t index = sc_hash(target->data.key, set->capacity);

    if (data_out != NULL) {
        *data_out = target->data;
    }
    node_unlink(set, index, target);
    free(target);
    set->size--;

    return true;
}