#include "disjoint_set_forest.h"
#include <stdio.h>

void f_test(void)
{
    FDisjointSets* sets = f_create(10);
    if (sets == NULL) {
        return;
    }
    if (!f_make_set(sets, 0) || !f_make_set(sets, 1) || !f_make_set(sets, 2) || !f_make_set(sets, 3)) {
        return;
    }
    bool same;
    if (f_same(sets, 0, 1, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 0, 2);
    if (f_same(sets, 0, 2, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 2, 3);
    if (f_same(sets, 2, 3, &same)) {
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
        f_test();
        break;
    }
    return 0;
}