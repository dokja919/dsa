#ifndef QUADRATIC_PROBING_HASH_TABLE_H
#define QUADRATIC_PROBING_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct QuadraticProbingHashTable QPUnorderedSet;

QPUnorderedSet* qp_create(void);
void qp_destroy(QPUnorderedSet* table);
bool qp_search(QPUnorderedSet* table, int key, size_t* index_out, Item* data_out);
bool qp_insert(QPUnorderedSet* table, Item data);
bool qp_delete_at(QPUnorderedSet* table, size_t index_out, Item* data_out);
bool qp_delete(QPUnorderedSet* table, int key, Item* data_out);

#endif /* QUADRATIC_PROBING_HASH_TABLE_H */
