#include "d_h_hash_table.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DH_THRESHOLD 0.7

enum {
    DH_INITIAL_CAPACITY = 11
};

struct DoubleHashingHashTable {
    Slot* slots;
    size_t capacity;
    size_t size;
    size_t used;
    double threshold;
};

DHUnorderedSet* dh_create(void)
{
    DHUnorderedSet* set = calloc(1, sizeof(*set));
    if (set == NULL) {
        return NULL;
    }
    set->capacity = DH_INITIAL_CAPACITY;
    set->slots = calloc(set->capacity, sizeof(*set->slots));
    if (set->slots == NULL) {
        free(set);
        return NULL;
    }
    set->threshold = DH_THRESHOLD;

    return set;
}
void dh_destroy(DHUnorderedSet* set)
{
    if (set == NULL) {
        return;
    }
    free(set->slots);
    free(set);
}
static size_t normalize_key(int key, size_t capacity)
{
    return (size_t)key % capacity;
}
static size_t hash1(int key, size_t capacity)
{
    return normalize_key(key, capacity);
}
static size_t hash2(int key, size_t capacity)
{
    return 1 + normalize_key(key, capacity - 1);
}
bool dh_search(DHUnorderedSet* set, int key, size_t* index_out, Item* data_out)
{
    if (set == NULL) {
        return false;
    }
    size_t initial = hash1(key, set->capacity);
    size_t offset = hash2(key, set->capacity);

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
static bool is_prime(size_t number)
{
    if (number < 2) {
        return false;
    }
    if (number % 2 == 0) {
        return number == 2;
    }
    for (size_t divisor = 3; divisor * divisor <= number; divisor += 2) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;
}
static size_t next_prime(size_t value)
{
    if (value <= 2) {
        return 2;
    }
    if (value % 2 == 0) {
        ++value;
    }
    while (!is_prime(value)) {
        value += 2;
    }
    return value;
}
static bool ensure_capacity(DHUnorderedSet* set)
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
        new_capacity = next_prime(set->capacity * 2);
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
        size_t offset = hash2(current->data.key, new_capacity);

        for (size_t i = 0; i < new_capacity; ++i) {
            size_t new_index = (initial + i * offset) % new_capacity;

            if (new_slots[new_index].state != SLOT_OCCUPIED) {
                new_slots[new_index] = *current;
                break;
            }
        }
    }
    free(set->slots);
    set->slots = new_slots;
    set->capacity = new_capacity;
    set->used = set->size;

    return true;
}
bool dh_insert(DHUnorderedSet* set, Item data)
{
    if (set == NULL) {
        return false;
    }
    size_t index;
    if (dh_search(set, data.key, &index, NULL)) {
        set->slots[index].data = data;
        return true;
    }
    if (!ensure_capacity(set)) {
        return false;
    }
    size_t initial = hash1(data.key, set->capacity);
    size_t offset = hash2(data.key, set->capacity);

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
bool dh_delete_at(DHUnorderedSet* set, size_t index, Item* data_out)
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
bool dh_delete(DHUnorderedSet* set, int key, Item* data_out)
{
    if (set == NULL) {
        return false;
    }
    size_t index;
    if (dh_search(set, key, &index, NULL) == false) {
        return false;
    }
    return dh_delete_at(set, index, data_out);
}
