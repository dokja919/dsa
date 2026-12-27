#include "disjoint_set_forest.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct DisjointSetForest {
    FElement* elements;
    size_t* parents;
    size_t* ranks;
    size_t element_count;
    size_t capacity;
};

FDisjointSet* f_create(size_t capacity)
{
    if (capacity == 0) {
        return NULL;
    }
    FDisjointSet* ds = calloc(1, sizeof(*ds));
    if (ds == NULL) {
        return NULL;
    }
    ds->elements = malloc(capacity * sizeof(*ds->elements));
    ds->parents = malloc(capacity * sizeof(*ds->parents));
    ds->ranks = calloc(capacity, sizeof(*ds->ranks));
    if (ds->elements == NULL || ds->parents == NULL || ds->ranks == NULL) {
        free(ds->elements);
        free(ds->parents);
        free(ds->ranks);
        free(ds);
        return NULL;
    }
    ds->capacity = capacity;

    return ds;
}
static bool search(FDisjointSet* ds, int key, size_t* index_out)
{
    if (ds == NULL) {
        return false;
    }
    for (size_t index = 0; index < ds->element_count; index++) {
        if (ds->elements[index] == key) {
            if (index_out != NULL) {
                *index_out = index;
            }
            return true;
        }
    }
    return false;
}
bool f_make_set(FDisjointSet* ds, FElement element)
{
    if (ds == NULL || ds->element_count >= ds->capacity) {
        return false;
    }
    if (search(ds, element, NULL)) {
        return false;
    }
    size_t index = ds->element_count;
    ds->elements[index] = element;
    ds->parents[index] = index;
    ds->ranks[index] = 0;
    ds->element_count++;

    return true;
}
bool f_find_at(FDisjointSet* ds, size_t index, size_t* root_index_out, int* root_element_out)
{
    if (ds == NULL || index >= ds->element_count || root_index_out == NULL) {
        return false;
    }
    size_t root_index = index;

    while (ds->parents[root_index] != root_index) {
        root_index = ds->parents[root_index];
    }
    *root_index_out = root_index;

    size_t current = index;

    while (ds->parents[current] != current) {
        size_t parent = ds->parents[current];
        ds->parents[current] = *root_index_out;
        current = parent;
    }
    if (root_element_out != NULL) {
        *root_element_out = ds->elements[root_index];
    }
    return true;
}
bool f_find(FDisjointSet* ds, int key, size_t* root_index_out, int* root_element_out)
{
    if (ds == NULL) {
        return false;
    }
    size_t index;
    if (search(ds, key, &index) == false) {
        return false;
    }
    return f_find_at(ds, index, root_index_out, root_element_out);
}
bool f_union_indices(FDisjointSet* ds, size_t index_a, size_t index_b)
{
    if (ds == NULL || index_a >= ds->element_count ||
        index_b >= ds->element_count) {
        return false;
    }
    size_t root_index_a, root_index_b;
    if (!f_find_at(ds, index_a, &root_index_a, NULL) ||
        !f_find_at(ds, index_b, &root_index_b, NULL)) {
        return false;
    }
    if (root_index_a == root_index_b) {
        return true;
    }
    if (ds->ranks[root_index_a] < ds->ranks[root_index_b]) {
        size_t temp = root_index_a;
        root_index_a = root_index_b;
        root_index_b = temp;
    }
    ds->parents[root_index_b] = root_index_a;

    if (ds->ranks[root_index_a] == ds->ranks[root_index_b]) {
        ds->ranks[root_index_a]++;
    }
    return true;
}
bool f_union(FDisjointSet* ds, int key_a, int key_b)
{
    if (ds == NULL) {
        return false;
    }
    size_t index_a, index_b;
    if (search(ds, key_a, &index_a) == false ||
        search(ds, key_b, &index_b) == false) {
        return false;
    }
    return f_union_indices(ds, index_a, index_b);
}
bool f_are_same_indices(FDisjointSet* ds, size_t index_a, size_t index_b, bool* are_same_out)
{
    if (ds == NULL || index_a >= ds->element_count ||
        index_b >= ds->element_count || are_same_out == NULL) {
        return false;
    }
    size_t root_index_a, root_index_b;
    if (!f_find_at(ds, index_a, &root_index_a, NULL) ||
        !f_find_at(ds, index_b, &root_index_b, NULL)) {
        return false;
    }
    *are_same_out = (root_index_a == root_index_b);

    return true;
}
bool f_are_same(FDisjointSet* ds, int key_a, int key_b, bool* are_same_out)
{
    if (ds == NULL || are_same_out == NULL) {
        return false;
    }
    size_t index_a;
    size_t index_b;
    if (!search(ds, key_a, &index_a) || !search(ds, key_b, &index_b)) {
        return false;
    }
    return f_are_same_indices(ds, index_a, index_b, are_same_out);
}
void f_print_set(FDisjointSet* ds, int key)
{
    if (ds == NULL) {
        return;
    }
    size_t target_index, target_root;
    if (!search(ds, key, &target_index) ||
        !f_find_at(ds, target_index, &target_root, NULL)) {
        return;
    }

    for (size_t i = 0; i < ds->element_count; i++) {
        size_t root;
        if (f_find_at(ds, i, &root, NULL) && root == target_root) {
            printf("%d -> ", ds->elements[i]);
        }
    }
    printf("\n");
}
void f_destroy(FDisjointSet* ds)
{
    if (ds == NULL) {
        return;
    }
    free(ds->elements);
    free(ds->parents);
    free(ds->ranks);
    free(ds);
}