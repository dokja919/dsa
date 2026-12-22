#include "disjoint_set_forest.h"
#include <stdbool.h>
#include <stdlib.h>

struct DisjointSetForest {
    size_t* parents;
    size_t* ranks;
    size_t capacity;
};

FDisjointSets* f_create(size_t capacity)
{
    if (capacity == 0) {
        return NULL;
    }
    FDisjointSets* sets = malloc(sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    sets->parents = malloc(capacity * sizeof(*sets->parents));
    if (sets->parents == NULL) {
        free(sets);
        return NULL;
    }
    for (size_t i = 0; i < capacity; i++) {
        sets->parents[i] = SIZE_MAX;
    }
    sets->ranks = calloc(capacity, sizeof(*sets->ranks));
    if (sets->ranks == NULL) {
        free(sets->parents);
        free(sets);
        return NULL;
    }
    sets->capacity = capacity;

    return sets;
}
bool f_make_set(FDisjointSets* sets, size_t index)
{
    if (sets == NULL || index >= sets->capacity) {
        return false;
    }
    if (sets->parents[index] != SIZE_MAX) {
        return false;
    }
    sets->parents[index] = index;
    sets->ranks[index] = 0;

    return true;
}
bool f_find(FDisjointSets* sets, size_t index, size_t* root)
{
    if (sets == NULL || index >= sets->capacity || root == NULL) {
        return false;
    }
    if (sets->parents[index] == SIZE_MAX) {
        return false;
    }
    size_t current = index;

    while (sets->parents[current] != current) {
        current = sets->parents[current];
    }
    *root = current;

    current = index;

    while (sets->parents[current] != current) {
        size_t parent = sets->parents[current];
        sets->parents[current] = *root;
        current = parent;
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
    if (!f_find(sets, index_1, &root_1) || !f_find(sets, index_2, &root_2)) {
        return false;
    }
    if (root_1 == root_2) {
        return false;
    }
    if (sets->ranks[root_1] < sets->ranks[root_2]) {
        size_t temp = root_1;
        root_1 = root_2;
        root_2 = temp;
    }
    sets->parents[root_2] = root_1;

    if (sets->ranks[root_1] == sets->ranks[root_2]) {
        sets->ranks[root_1]++;
    }
    return true;
}
bool f_is_same(FDisjointSets* sets, size_t index_1, size_t index_2, bool* same)
{
    if (sets == NULL || index_1 >= sets->capacity ||
        index_2 >= sets->capacity || same == NULL) {
        return false;
    }
    size_t root_1;
    size_t root_2;

    if (!f_find(sets, index_1, &root_1) ||
        !f_find(sets, index_2, &root_2)) {
        return false;
    }
    *same = (root_1 == root_2);

    return true;
}
void f_destroy(FDisjointSets* sets)
{
    if (sets == NULL) {
        return;
    }
    free(sets->parents);
    free(sets->ranks);
    free(sets);
}