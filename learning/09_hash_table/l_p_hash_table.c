#include "l_p_hash_table.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define LP_THRESHOLD 0.7

enum {
    LP_INITIAL_CAPACITY = 8 // 16
};

struct LinearProbingHashTable {
    Slot* slots;
    size_t capacity;
    size_t size;
    size_t used;
    double threshold;
};

LPUnorderedSet* lp_create(void)
{
    LPUnorderedSet* set = calloc(1, sizeof(*set));
    if (set == NULL) {
        return NULL;
    }
    set->capacity = LP_INITIAL_CAPACITY;
    set->slots = calloc(set->capacity, sizeof(*set->slots));
    if (set->slots == NULL) {
        free(set);
        return NULL;
    }
    set->threshold = LP_THRESHOLD;

    return set;
}
void lp_destroy(LPUnorderedSet* set)
{
    if (set == NULL) {
        return;
    }
    free(set->slots);
    free(set);
}
static size_t hash1(int key, size_t capacity)
{
    return (size_t)key % capacity;
}
bool lp_search(LPUnorderedSet* set, int key, size_t* index_out, Item* data_out)
{
    if (set == NULL) {
        return false;
    }
    size_t initial = hash1(key, set->capacity);
    size_t offset = 1;

    for (size_t i = 0; i < set->capacity; i++) {
        size_t index = (initial + i * offset) % set->capacity;
        Slot* target = &set->slots[index];

        if (target->state == SLOT_EMPTY) {
            return false;
        }
        if (target->state == SLOT_OCCUPIED && target->data.key == key) {

            if (index_out != NULL) {
                *index_out = index;
            }
            if (data_out != NULL) {
                *data_out = target->data;
            }
            return true;
        }
    }
    return false;
}
static bool ensure_capacity(LPUnorderedSet* set)
{
    if (set == NULL) {
        return false;
    }
    double used_load_factor = (double)set->used / (double)set->capacity;
    if (used_load_factor < set->threshold) {
        return true;
    }
    size_t new_capacity = set->capacity;
    double load_factor = (double)set->size / (double)set->capacity;
    if (load_factor >= set->threshold) {
        new_capacity *= 2;
    }
    Slot* new_slots = calloc(new_capacity, sizeof(*new_slots));
    if (new_slots == NULL) {
        return false;
    }
    for (size_t old_index = 0; old_index < set->capacity; old_index++) {

        Slot* current = &set->slots[old_index];

        if (current->state != SLOT_OCCUPIED) {
            continue;
        }
        size_t initial = hash1(current->data.key, new_capacity);
        size_t offset = 1;
        size_t i = 0;
        size_t new_index;

        do {
            new_index = (initial + i * offset) % new_capacity;
            i++;
        } while (new_slots[new_index].state == SLOT_OCCUPIED);

        new_slots[new_index] = *current;
    }
    free(set->slots);
    set->slots = new_slots;
    set->capacity = new_capacity;
    set->used = set->size;

    return true;
}
bool lp_insert(LPUnorderedSet* set, Item data)
{
    if (set == NULL) {
        return false;
    }
    size_t index;
    if (lp_search(set, data.key, &index, NULL)) {
        set->slots[index].data = data;
        return true;
    }
    if (ensure_capacity(set) == false) {
        return false;
    }
    size_t initial = hash1(data.key, set->capacity);
    size_t offset = 1;

    for (size_t i = 0; i < set->capacity; i++) {
        index = (initial + i * offset) % set->capacity;
        Slot* slot = &set->slots[index];

        if (slot->state != SLOT_OCCUPIED) {
            slot->data = data;
            set->size++;
            if (slot->state == SLOT_EMPTY) {
                set->used++;
            }
            slot->state = SLOT_OCCUPIED;

            return true;
        }
    }
    return false;
}
bool lp_delete_at(LPUnorderedSet* set, size_t index, Item* data_out)
{
    if (set == NULL || index >= set->capacity) {
        return false;
    }
    Slot* target = &set->slots[index];
    if (target->state != SLOT_OCCUPIED) {
        return false;
    }
    if (data_out != NULL) {
        *data_out = target->data;
    }
    target->state = SLOT_DELETED;
    set->size--;

    return true;
}
bool lp_delete(LPUnorderedSet* set, int key, Item* data_out)
{
    if (set == NULL) {
        return false;
    }
    size_t index;
    if (lp_search(set, key, &index, NULL) == false) {
        return false;
    }
    return lp_delete_at(set, index, data_out);
}