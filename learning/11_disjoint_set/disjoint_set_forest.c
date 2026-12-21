#include "disjoint_set_forest.h"
#include <stdbool.h>
#include <stdlib.h>

struct DisjointSetForest {
    int* parents;
    size_t capacity;
};

FDisjointSets* f_create(size_t capacity)
{
    FDisjointSets* sets = malloc(sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    if (capacity == 0) {
        capacity = 1;
    }
    sets->parents = malloc(capacity * sizeof(*sets->parents));
    if (sets->parents == NULL) {
        free(sets);
        return NULL;
    }
    for (size_t i = 0; i < capacity; i++) {
        sets->parents[i] = INT_MIN;
    }
    sets->capacity = capacity;

    return sets;
}
bool f_make_set(FDisjointSets* sets, size_t index)
{
    if (sets == NULL || index >= sets->capacity) {
        return false;
    }
    sets->parents[index] = -1;

    return true;
}
bool f_find(FDisjointSets* sets, size_t index, size_t* root)
{
    if (sets == NULL || index >= sets->capacity || root == NULL) {
        return false;
    }
    *root = index;

    while (sets->parents[*root] >= 0) {
        *root = sets->parents[*root];
    }
    return true;
}
bool f_union(FDisjointSets* sets, size_t index_1, size_t index_2)
{
    if (sets == NULL || index_1 >= sets->capacity || index_2 >= sets->capacity) {
        return false;
    }
    size_t root_1;
    size_t root_2;
    if (f_find(sets, index_1, &root_1) == false || f_find(sets, index_2, &root_2) == false) {
        return false;
    }
    if (root_1 == root_2) {
        return false;
    }
    if (sets->parents[root_1] > sets->parents[root_2]) {
        size_t temp = root_1;
        root_1 = root_2;
        root_2 = temp;
    }
    sets->parents[root_1] += sets->parents[root_2];
    sets->parents[root_2] = root_1;

    return true;
}
bool f_same(FDisjointSets* sets, size_t index_1, size_t index_2)
{
    if (sets == NULL || index_1 >= sets->capacity || index_2 >= sets->capacity) {
        return false;
    }
    size_t root_1;
    size_t root_2;
    if (f_find(sets, 0, &root_1) && f_find(sets, 1, &root_2)) {
        return root_1 == root_2;
    }
    return false;
}
void f_destroy(FDisjointSets* sets)
{
    if (sets == NULL) {
        return;
    }
    free(sets->parents);
    free(sets);
}