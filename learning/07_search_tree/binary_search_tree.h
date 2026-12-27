#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int key;
} BSItem;
typedef struct BSNode* BSIter;
typedef struct BinarySearchTree BSOrderedSet;

BSOrderedSet* bs_create(void);
void bs_destroy(BSOrderedSet* set);
bool bs_insert(BSOrderedSet* set, BSItem data);
bool bs_search(BSOrderedSet* set, int key, BSIter* iter_out, BSItem* data_out);
bool bs_delete(BSOrderedSet* set, int key, BSItem* data_out);
bool bs_delete_iter(BSOrderedSet* set, BSIter target, BSItem* data_out);
void bs_print(BSOrderedSet* set);

#endif
