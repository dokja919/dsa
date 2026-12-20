#include "disjoint_set_forest.h"

struct DisjointSetForest {
    int* parents;
};

FDisjointSet* f_create(size_t capacity)
{
    FDisjointSet* sets = malloc(sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    if (capacity == 0) {
        capacity = 1;
    }
    sets->parents = calloc(capacity, sizeof(*sets->parents));
    if (sets->parents == NULL) {
        return NULL;
    }
    return sets;
}
void f_make_set(FDisjointSet* sets, int index)
{
    if (sets == NULL) {
        return;
    }
    sets->parents[index] = -1;
}
int f_find(FDisjointSet* sets, int index)
{
    if (sets == NULL) {
        return;
    }
    while (sets->parents[index] != -1) {
        index = sets->parents[index];
    }
    return index;
}
void f_union(FDisjointSet* sets, int index_1, int index_2)
{
    if (sets == NULL) {
        return;
    }
    index_1 = f_find(sets, index_1);
    index_2 = f_find(sets, index_2);

    if (index_1 != index_2) {
        sets->parents[index_2] = index_1;
    }
}
void f_destroy(FDisjointSet* sets)
{
    if (sets == NULL) {
        return;
    }
    free(sets->parents);
    free(sets);
}
