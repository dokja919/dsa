#ifndef LINEAR_PROBING_HASH_TABLE_H
#define LINEAR_PROBING_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct LinearProbingHashTable LPUnorderedSet;

LPUnorderedSet* lp_create(void);
void lp_destroy(LPUnorderedSet* set);
bool lp_insert(LPUnorderedSet* set, Item data);
bool lp_search(LPUnorderedSet* set, int key, size_t* index_out, Item* data_out);
bool lp_delete_at(LPUnorderedSet* set, size_t index, Item* data_out);
bool lp_delete(LPUnorderedSet* set, int key, Item* data_out);

#endif // !LINEAR_PROBING_HASH_TABLE_H
