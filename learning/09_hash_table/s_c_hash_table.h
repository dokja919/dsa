#ifndef S_C_HASH_TABLE_H
#define S_C_HASH_TABLE_H

#include "hash_table_common.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct SCNode* SCIter;
typedef struct SeparateChainingHashTable SCSet;

SCSet* sc_create(void);
void sc_destroy(SCSet* table);
bool sc_insert(SCSet* table, Item data);
bool sc_search(SCSet* table, int key, SCIter* iter_out, Item* data_out);
bool sc_delete(SCSet* table, int key, Item* data_out);
bool sc_delete_iter(SCSet* table, SCIter iter, Item* data_out);

#endif
