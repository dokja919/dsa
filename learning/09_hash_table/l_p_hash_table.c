#include "l_p_hash_table.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define LP_THRESHOLD 0.7

enum {
    LP_INITIAL_CAPACITY = 8 // 16
};

typedef enum {
    SLOT_EMPTY,
    SLOT_OCCUPIED,
    SLOT_DELETED
} LPState;

typedef struct {
    LPItem data;
    LPState state;
} LPSlot;

struct LinearProbingHashTable {
    LPSlot* slots;
    size_t capacity;
    size_t size;
    size_t used;
    double threshold;
};

LPSet* lp_create(void)
{
    LPSet* table = calloc(1, sizeof(*table));
    if (table == NULL) {
        return NULL;
    }
    table->capacity = LP_INITIAL_CAPACITY;
    table->slots = calloc(table->capacity, sizeof(*table->slots));
    if (table->slots == NULL) {
        free(table);
        return NULL;
    }
    table->threshold = LP_THRESHOLD;

    return table;
}
void lp_destroy(LPSet* table)
{
    if (table == NULL) {
        return;
    }
    free(table->slots);
    free(table);
}
static size_t hash1(int key, size_t capacity)
{
    return (size_t)key % capacity;
}
bool lp_search(LPSet* table, int key, size_t* index_out, LPItem* data_out)
{
    if (table == NULL) {
        return false;
    }
    size_t initial = hash1(key, table->capacity);
    size_t offset = 1;

    for (size_t i = 0; i < table->capacity; i++) {
        size_t index = (initial + i * offset) % table->capacity;
        LPSlot* target = &table->slots[index];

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
static bool ensure_capacity(LPSet* table)
{
    if (table == NULL) {
        return false;
    }
    double used_load_factor = (double)table->used / (double)table->capacity;
    if (used_load_factor < table->threshold) {
        return true;
    }
    size_t new_capacity = table->capacity;
    double load_factor = (double)table->size / (double)table->capacity;
    if (load_factor >= table->threshold) {
        new_capacity *= 2;
    }
    LPSlot* new_slots = calloc(new_capacity, sizeof(*new_slots));
    if (new_slots == NULL) {
        return false;
    }
    for (size_t old_index = 0; old_index < table->capacity; old_index++) {

        LPSlot* current = &table->slots[old_index];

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
    free(table->slots);
    table->slots = new_slots;
    table->capacity = new_capacity;
    table->used = table->size;

    return true;
}
bool lp_insert(LPSet* table, LPItem data)
{
    if (table == NULL) {
        return false;
    }
    size_t index;
    if (lp_search(table, data.key, &index, NULL)) {
        table->slots[index].data = data;
        return true;
    }
    if (ensure_capacity(table) == false) {
        return false;
    }
    size_t initial = hash1(data.key, table->capacity);
    size_t offset = 1;

    for (size_t i = 0; i < table->capacity; i++) {
        index = (initial + i * offset) % table->capacity;
        LPSlot* slot = &table->slots[index];

        if (slot->state != SLOT_OCCUPIED) {
            slot->data = data;
            table->size++;
            if (slot->state == SLOT_EMPTY) {
                table->used++;
            }
            slot->state = SLOT_OCCUPIED;

            return true;
        }
    }
    return false;
}
bool lp_delete_at(LPSet* table, size_t index, LPItem* data_out)
{
    if (table == NULL || index >= table->capacity) {
        return false;
    }
    LPSlot* target = &table->slots[index];
    if (target->state != SLOT_OCCUPIED) {
        return false;
    }
    if (data_out != NULL) {
        *data_out = target->data;
    }
    target->state = SLOT_DELETED;
    table->size--;

    return true;
}
bool lp_delete(LPSet* table, int key, LPItem* data_out)
{
    if (table == NULL) {
        return false;
    }
    size_t index;
    if (lp_search(table, key, &index, NULL) == false) {
        return false;
    }
    return lp_delete_at(table, index, data_out);
}