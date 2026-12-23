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
bool f_make_set(FDisjointSets* sets, size_t element)
{
    if (sets == NULL || element >= sets->capacity) {
        return false;
    }
    if (sets->parents[element] != SIZE_MAX) {
        return false;
    }
    sets->parents[element] = element;
    sets->ranks[element] = 0;

    return true;
}
bool f_find(FDisjointSets* sets, size_t element, size_t* repr_out)
{
    if (sets == NULL || element >= sets->capacity || repr_out == NULL) {
        return false;
    }
    if (sets->parents[element] == SIZE_MAX) {
        return false;
    }
    size_t current = element;

    while (sets->parents[current] != current) {
        current = sets->parents[current];
    }
    *repr_out = current;

    current = element;

    while (sets->parents[current] != current) {
        size_t parent = sets->parents[current];
        sets->parents[current] = *repr_out;
        current = parent;
    }
    return true;
}
bool f_union(FDisjointSets* sets, size_t element_a, size_t element_b)
{
    if (sets == NULL || element_a >= sets->capacity || element_b >= sets->capacity) {
        return false;
    }
    size_t root_1;
    size_t root_2;
    if (!f_find(sets, element_a, &root_1) || !f_find(sets, element_b, &root_2)) {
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
bool f_are_same(FDisjointSets* sets, size_t element_a, size_t element_b, bool* same_out)
{
    if (sets == NULL || element_a >= sets->capacity ||
        element_b >= sets->capacity || same_out == NULL) {
        return false;
    }
    size_t root_1;
    size_t root_2;

    if (!f_find(sets, element_a, &root_1) ||
        !f_find(sets, element_b, &root_2)) {
        return false;
    }
    *same_out = (root_1 == root_2);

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