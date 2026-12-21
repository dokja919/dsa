#ifndef LINEAR_PROBING_HASH_TABLE_H
#define LINEAR_PROBING_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct LinearProbingHashTable LPUnorderedSet;

LPUnorderedSet* lp_create(void);
void lp_destroy(LPUnorderedSet* table);
bool lp_insert(LPUnorderedSet* table, Item data);
bool lp_search(LPUnorderedSet* table, int key, size_t* index_out, Item* data_out);
bool lp_delete_at(LPUnorderedSet* table, size_t index, Item* data_out);
bool lp_delete(LPUnorderedSet* table, int key, Item* data_out);

#endif // !LINEAR_PROBING_HASH_TABLE_H
