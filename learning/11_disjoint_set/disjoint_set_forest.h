#ifndef DISJOINT_SET_FOREST_H
#define DISJOINT_SET_FOREST_H

#include <stdbool.h>
#include <stddef.h>

typedef int FElement;

typedef struct DisjointSetForest FDisjointSet;

FDisjointSet* f_create(size_t set_count);
bool f_make_set(FDisjointSet* ds, FElement element);
bool f_find_at(FDisjointSet* ds, size_t index, size_t* root_index_out, int* root_element_out);
bool f_find(FDisjointSet* ds, int key, size_t* root_index_out, int* root_element_out);
bool f_union_indices(FDisjointSet* ds, size_t index_a, size_t index_b);
bool f_union(FDisjointSet* ds, int key_a, int key_b);
bool f_are_same_indices(FDisjointSet* ds, size_t index_a, size_t index_b, bool* are_same_out);
bool f_are_same(FDisjointSet* ds, int key_a, int key_b, bool* are_same_out);
void f_print_set(FDisjointSet* ds, int key);
void f_destroy(FDisjointSet* ds);

#endif