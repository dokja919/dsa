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
    if (f_are_same(sets, 0, 1, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 0, 2);
    if (f_are_same(sets, 0, 2, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }

    f_union(sets, 2, 3);
    if (f_are_same(sets, 2, 3, &same)) {
        printf("Same: %d\n", same);
    } else {
        printf("Operation failed\n");
    }
    f_destroy(sets);
}
void ll_test(void)
{
    // DisjointSet dsu = { 0 };

    // if (!ll_make_set(&dsu, 7)) {
    //     printf("초기화 실패\n");
    //     return 1;
    // }

    // ll_union(&dsu, 0, 1);
    // ll_union(&dsu, 2, 3);
    // ll_union(&dsu, 1, 2);
    // ll_union(&dsu, 5, 6);

    // printf("현재 집합:\n");
    // print_sets(&dsu);

    // printf("\nFIND-SET(3): %d\n", ll_find(&dsu, 3));
    // printf("FIND-SET(6): %d\n", ll_find(&dsu, 6));

    // printf("\nUNION(0, 3): %d\n", ll_union(&dsu, 0, 3));

    // destroy_set(&dsu);
}
int main(void)
{
    size_t set_number = 0;

    switch (set_number) {
    case 0:
        f_test();
        break;
    case 1:
        ll_test();
        break;
    }
    return 0;
}