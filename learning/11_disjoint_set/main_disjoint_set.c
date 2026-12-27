#include "disjoint_set_forest.h"
#include "disjoint_set_list.h"
#include <stdio.h>

void l_test(void)
{
    LElement elements[] = { 10, 20, 30, 40 };
    size_t count = sizeof(elements) / sizeof(elements[0]);
    LDisjointSet* sets = l_create(count);
    if (sets == NULL) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        if (!l_make_set(sets, elements[i])) {
            l_destroy(sets);
            return;
        }
    }
    printf("[Initial sets]\n");
    for (size_t i = 0; i < count; i++) {
        l_print_set(sets, elements[i]);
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
    LElement elements[] = { 10, 20, 30, 40 };
    size_t count = sizeof(elements) / sizeof(elements[0]);
    FDisjointSets* sets = f_create(count);
    if (sets == NULL) {
        return;
    }
    if (!f_make_set(sets, 10) || !f_make_set(sets, 20) ||
        !f_make_set(sets, 30) || !f_make_set(sets, 40)) {
        return;
    }
    bool same;
    if (f_are_same(sets, 10, 20, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 10, 30);
    if (f_are_same(sets, 10, 30, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 30, 40);
    if (f_are_same(sets, 30, 40, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }
    f_destroy(sets);
}
int main(void)
{
    size_t set_number = 0;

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