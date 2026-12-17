#ifndef HASH_TABLE_COMMON_H
#define HASH_TABLE_COMMON_H

typedef struct {
    int key;
} Item;

typedef enum {
    SLOT_EMPTY,
    SLOT_OCCUPIED,
    SLOT_DELETED
} SlotState;

typedef struct {
    Item data;
    SlotState state;
} Slot;

// typedef struct {
//     size_t capacity;
//     size_t size;
//     float threshold;
// } HashTableInfo;

#endif // !HASH_TABLE_COMMON_H
