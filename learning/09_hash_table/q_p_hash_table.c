#include "q_p_hash_table.h"
#include <stdbool.h>
#include <stdlib.h>

#define QP_THRESHOLD 0.5

enum {
    QP_INITIAL_CAPACITY = 11
};

typedef enum {
    SLOT_EMPTY,
    SLOT_OCCUPIED,
    SLOT_DELETED
} QPState;

typedef struct {
    QPItem data;
    QPState state;
} QPSlot;

struct QuadraticProbingHashTable {
    QPSlot* slots;
    size_t capacity;
    size_t size;
    size_t used;
    double threshold;
};

QPSet* qp_create(void)
{
    QPSet* table = calloc(1, sizeof(*table));
    if (table == NULL) {
        return NULL;
    }
    table->capacity = QP_INITIAL_CAPACITY;
    table->slots = calloc(table->capacity, sizeof(*table->slots));
    if (table->slots == NULL) {
        free(table);
        return NULL;
    }
    table->threshold = QP_THRESHOLD;

    return table;
}
void qp_destroy(QPSet* table)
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
static size_t probe_count(size_t capacity)
{
    return capacity / 2 + 1;
}
bool qp_search(QPSet* table, int key, size_t* index_out, QPItem* data_out)
{
    if (table == NULL) {
        return false;
    }
    size_t initial = hash1(key, table->capacity);
    size_t n = probe_count(table->capacity);

    for (size_t i = 0; i < n; ++i) {
        size_t offset = i;
        size_t index = (initial + i * offset) % table->capacity;
        QPSlot* target = &table->slots[index];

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
static bool ensure_capacity(QPSet* table)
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
        new_capacity = next_prime(table->capacity * 2);
    }
    QPSlot* new_slots = calloc(new_capacity, sizeof(*new_slots));
    if (new_slots == NULL) {
        return false;
    }
    size_t n = probe_count(new_capacity);

    for (size_t old_index = 0; old_index < table->capacity; old_index++) {

        QPSlot* current = &table->slots[old_index];

        if (current->state != SLOT_OCCUPIED) {
            continue;
        }
        size_t initial = hash1(current->data.key, new_capacity);
        bool inserted = false;

        for (size_t i = 0; i < n; ++i) {
            size_t offset = i;
            size_t new_index = (initial + i * offset) % new_capacity;

            if (new_slots[new_index].state != SLOT_OCCUPIED) {
                new_slots[new_index] = *current;
                inserted = true;
                break;
            }
        }
        if (!inserted) {
            free(new_slots);
            return false;
        }
    }
    free(table->slots);
    table->slots = new_slots;
    table->capacity = new_capacity;
    table->used = table->size;

    return true;
}
bool qp_insert(QPSet* table, QPItem data)
{
    if (table == NULL) {
        return false;
    }
    size_t index;
    if (qp_search(table, data.key, &index, NULL)) {
        table->slots[index].data = data;
        return true;
    }
    if (!ensure_capacity(table)) {
        return false;
    }
    size_t initial = hash1(data.key, table->capacity);
    size_t n = probe_count(table->capacity);

    for (size_t i = 0; i < n; ++i) {
        size_t offset = i;
        index = (initial + i * offset) % table->capacity;
        QPSlot* slot = &table->slots[index];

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
bool qp_delete_at(QPSet* table, size_t index, QPItem* data_out)
{
    if (table == NULL || index >= table->capacity) {
        return false;
    }
    QPSlot* target = &table->slots[index];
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
bool qp_delete(QPSet* table, int key, QPItem* data_out)
{
    if (table == NULL) {
        return false;
    }
    size_t index;
    if (!qp_search(table, key, &index, NULL)) {
        return false;
    }
    return qp_delete_at(table, index, data_out);
}
