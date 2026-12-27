#include "disjoint_set_forest.h"
#include "disjoint_set_list.h"
#include <stdio.h>

void l_test(void)
{
    LElement keys[] = { 10, 20, 30, 40 };
    size_t count = sizeof(keys) / sizeof(keys[0]);
    LDisjointSet* sets = l_create(count);
    if (sets == NULL) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        if (!l_make_set(sets, keys[i])) {
            l_destroy(sets);
            return;
        }
    }
    printf("[Initial sets]\n");
    for (size_t i = 0; i < count; i++) {
        l_print_set(sets, keys[i]);
    }
    NodeHandle handle_a, handle_b;
    LElement root_element;
    bool are_same;

    printf("\n[FIND(10)]\n");
    if (!l_find(sets, 10, &handle_a, &root_element)) {
        l_destroy(sets);
        return;
    }
    printf("Root: %d\n", root_element);

    printf("\n[FIND(30)]\n");
    if (!l_find(sets, 30, &handle_b, &root_element)) {
        l_destroy(sets);
        return;
    }
    printf("Root: %d\n", root_element);

    printf("\n[UNION(10, 20)]\n");
    if (!l_union(sets, 10, 20)) {
        l_destroy(sets);
        return;
    }
    l_print_set(sets, 20);

    printf("\n[UNION_HANDLES(10, 30)]\n");
    if (!l_union_handles(sets, handle_a, handle_b)) {
        l_destroy(sets);
        return;
    }
    l_print_set(sets, 30);

    printf("\n[ARE_SAME(10, 40)]\n");
    if (!l_are_same(sets, 10, 40, &are_same)) {
        l_destroy(sets);
        return;
    }
    printf("%s\n", are_same ? "Same set" : "Different sets");

    printf("\n[ARE_SAME_HANDLES(10, 30)]\n");
    if (!l_are_same_handles(handle_a, handle_b, &are_same)) {
        l_destroy(sets);
        return;
    }
    printf("%s\n", are_same ? "Same set" : "Different sets");

    l_destroy(sets);
}
void f_test(void)
{
    FElement keys[] = { 10, 20, 30, 40 };
    size_t count = sizeof(keys) / sizeof(keys[0]);
    FDisjointSets* sets = f_create(count);
    if (sets == NULL) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        if (!f_make_set(sets, keys[i])) {
            f_destroy(sets);
            return;
        }
    }
    printf("[Forest: Initial sets]\n");
    for (size_t i = 0; i < count; i++) {
        f_print_set(sets, keys[i]);
    }
    size_t index_a, index_b;
    size_t root_index;
    FElement root_element;
    bool are_same;

    printf("\n[FIND(10)]\n");
    if (!f_find(sets, 10, &index_a, &root_element)) {
        f_destroy(sets);
        return;
    }
    printf("Root: %d (index: %zu)\n", root_element, index_a);

    printf("\n[FIND(30)]\n");
    if (!f_find(sets, 30, &index_b, &root_element)) {
        f_destroy(sets);
        return;
    }
    printf("Root: %d (index: %zu)\n", root_element, index_b);

    printf("\n[UNION(10, 20)]\n");
    if (!f_union(sets, 10, 20)) {
        f_destroy(sets);
        return;
    }
    f_print_set(sets, 20);

    printf("\n[UNION_INDICES(10, 30)]\n");
    if (!f_union_indices(sets, index_a, index_b)) {
        f_destroy(sets);
        return;
    }
    f_print_set(sets, 30);

    printf("\n[ARE_SAME(10, 40)]\n");
    if (!f_are_same(sets, 10, 40, &are_same)) {
        f_destroy(sets);
        return;
    }
    printf("%s\n", are_same ? "Same set" : "Different sets");

    printf("\n[ARE_SAME_INDICES(10, 30)]\n");
    if (!f_are_same_indices(sets, index_a, index_b, &are_same)) {
        f_destroy(sets);
        return;
    }
    printf("%s\n", are_same ? "Same set" : "Different sets");

    if (f_find_at(sets, index_a, &root_index, &root_element)) {
        printf("\n[FIND_AT(%zu)] Root: %d (index: %zu)\n",
               index_a, root_element, root_index);
    }
    f_destroy(sets);
}
int main(void)
{
    size_t set_number = 1;

    switch (set_number) {
    case 0:
        l_test();
        break;
    case 1:
        f_test();
        break;
    }
    return 0;
}