#ifndef DOUBLE_HASHING_HASH_TABLE_H
#define DOUBLE_HASHING_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct DoubleHashingHashTable DHUnorderedSet;

DHUnorderedSet* dh_create(void);
void dh_destroy(DHUnorderedSet* set);
bool dh_search(DHUnorderedSet* set, int key, size_t* index_out, Item* data_out);
bool dh_insert(DHUnorderedSet* set, Item data);
bool dh_delete_at(DHUnorderedSet* set, size_t index, Item* data_out);
bool dh_delete(DHUnorderedSet* set, int key, Item* data_out);

#endif // !DOUBLE_HASHING_HASH_TABLE_H
