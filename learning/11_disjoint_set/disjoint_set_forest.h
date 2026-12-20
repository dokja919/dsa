#ifndef DISJOINT_SET_FOREST_H
#define DISJOINT_SET_FOREST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct DisjointSetForest FDisjointSet;

FDisjointSet* f_create(size_t capacity);
void f_make_set(FDisjointSet* sets, int index);
int f_find(FDisjointSet* sets, int index);
void f_union(FDisjointSet* sets, int set1, int set2);
void f_destroy(FDisjointSet* sets);

#endif