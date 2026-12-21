#ifndef S_C_HASH_TABLE_H
#define S_C_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct SCNode* SCIter;
typedef struct SeparateChainingHashTable SCUnorderedSet;

SCUnorderedSet* sc_create(void);
void sc_destroy(SCUnorderedSet* table);
bool sc_insert(SCUnorderedSet* table, Item data);
bool sc_search(SCUnorderedSet* table, int key, SCIter* iter_out, Item* data_out);
bool sc_delete(SCUnorderedSet* table, int key, Item* data_out);
bool sc_delete_iter(SCUnorderedSet* table, SCIter iter, Item* data_out);

#endif
