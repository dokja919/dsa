#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int key;
} BSTElement;
typedef struct BinarySearchTree BSTOrderedSet;

BSTOrderedSet *bst_create(void);
void bst_destroy(BSTOrderedSet *bst);
bool bst_insert(BSTOrderedSet *bst, BSTElement data);
bool bst_delete(BSTOrderedSet *bst, int key, BSTElement *data);
bool bst_search(BSTOrderedSet *bst, int key, BSTElement *data);
void bst_print(BSTOrderedSet *bst);

#endif