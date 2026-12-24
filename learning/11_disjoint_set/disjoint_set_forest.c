#include "disjoint_set_forest.h"
#include <stdbool.h>
#include <stdlib.h>

struct DisjointSetForest {
    size_t* parents;
    size_t* ranks;
    size_t set_count;
};

FDisjointSets* f_create(size_t set_count)
{
    if (set_count == 0) {
        return NULL;
    }
    FDisjointSets* sets = malloc(sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    sets->parents = malloc(set_count * sizeof(*sets->parents));
    if (sets->parents == NULL) {
        free(sets);
        return NULL;
    }
    for (size_t i = 0; i < set_count; i++) {
        sets->parents[i] = SIZE_MAX;
    }
    sets->ranks = calloc(set_count, sizeof(*sets->ranks));
    if (sets->ranks == NULL) {
        free(sets->parents);
        free(sets);
        return NULL;
    }
    sets->set_count = set_count;

    return sets;
}
bool f_make_set(FDisjointSets* sets, size_t data)
{
    if (sets == NULL || data >= sets->set_count) {
        return false;
    }
    if (sets->parents[data] != SIZE_MAX) {
        return false;
    }
    sets->parents[data] = data;
    sets->ranks[data] = 0;

    return true;
}
bool f_find(FDisjointSets* sets, size_t data, size_t* repr_out)
{
    if (sets == NULL || data >= sets->set_count || repr_out == NULL) {
        return false;
    }
    if (sets->parents[data] == SIZE_MAX) {
        return false;
    }
    size_t current = data;

    while (sets->parents[current] != current) {
        current = sets->parents[current];
    }
    *repr_out = current;

    current = data;

    while (sets->parents[current] != current) {
        size_t parent = sets->parents[current];
        sets->parents[current] = *repr_out;
        current = parent;
    }
    return true;
}
bool f_union(FDisjointSets* sets, size_t element_a, size_t element_b)
{
    if (sets == NULL || element_a >= sets->set_count || element_b >= sets->set_count) {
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
    if (sets == NULL || element_a >= sets->set_count ||
        element_b >= sets->set_count || same_out == NULL) {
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