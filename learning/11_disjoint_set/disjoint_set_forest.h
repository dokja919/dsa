#ifndef DISJOINT_SET_FOREST_H
#define DISJOINT_SET_FOREST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct DisjointSetForest FDisjointSets;

FDisjointSets* f_create(size_t capacity);
bool f_make_set(FDisjointSets* sets, size_t index);
bool f_find(FDisjointSets* sets, size_t index, size_t* root);
bool f_union(FDisjointSets* sets, size_t index_1, size_t index_2);
bool f_is_same(FDisjointSets* sets, size_t index_1, size_t index_2);
void f_destroy(FDisjointSets* sets);

#endif