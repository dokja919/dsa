#ifndef DISJOINT_SET_LINKED_LIST_H
#define DISJOINT_SET_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

// typedef size_t Item;
//  typedef struct Node* Iter;
typedef struct DisjointSetLinkedList LLDisjointSets;

LLDisjointSets* ll_create(size_t capacity);
bool ll_make_set(LLDisjointSets* sets, size_t index);
bool ll_find(LLDisjointSets* sets, size_t index, size_t* root);
bool ll_union(LLDisjointSets* sets, size_t index_1, size_t index_2);
bool ll_is_same(LLDisjointSets* sets, size_t index_1, size_t index_2);
void ll_destroy(LLDisjointSets* sets);

#endif