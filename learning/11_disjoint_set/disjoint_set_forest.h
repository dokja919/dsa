#ifndef DISJOINT_SET_FOREST_H
#define DISJOINT_SET_FOREST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct DisjointSetForest FDisjointSets;

FDisjointSets* f_create(size_t capacity);
bool f_make_set(FDisjointSets* sets, size_t element);
bool f_find(FDisjointSets* sets, size_t element, size_t* repr_out);
bool f_union(FDisjointSets* sets, size_t element_a, size_t element_b);
bool f_are_same(FDisjointSets* sets, size_t element_a, size_t element_b, bool* same_out);
void f_destroy(FDisjointSets* sets);

#endif