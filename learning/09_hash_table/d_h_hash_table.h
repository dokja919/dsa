#ifndef DOUBLE_HASHING_HASH_TABLE_H
#define DOUBLE_HASHING_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct DoubleHashingHashTable DHSet;

DHSet* dh_create(void);
void dh_destroy(DHSet* table);
bool dh_search(DHSet* table, int key, size_t* index_out, Item* data_out);
bool dh_insert(DHSet* table, Item data);
bool dh_delete_at(DHSet* table, size_t index, Item* data_out);
bool dh_delete(DHSet* table, int key, Item* data_out);

#endif // !DOUBLE_HASHING_HASH_TABLE_H
