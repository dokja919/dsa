#ifndef DISJOINT_SET_LINKED_LIST_H
#define DISJOINT_SET_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int Element;
typedef struct Node* NodeHandle;
typedef struct DisjointSetLinkedList LLDisjointSets;

LLDisjointSets* ll_create(size_t set_count);
bool ll_make_set(LLDisjointSets* sets, size_t data);
bool ll_find(LLDisjointSets* sets, size_t data, size_t* root);
bool ll_union(LLDisjointSets* sets, size_t index_1, size_t index_2);
bool ll_is_same(LLDisjointSets* sets, size_t index_1, size_t index_2);
void ll_destroy(LLDisjointSets* sets);

#endif