#include "disjoint_set_forest.h"

void f_test(void)
{
    size_t root_1;
    size_t root_2;
    FDisjointSets* sets = f_create(10);
    if (sets == NULL) {
        return;
    }
    f_make_set(sets, 0);
    f_make_set(sets, 1);
    f_make_set(sets, 2);
    f_make_set(sets, 3);

    printf("Set0 == Set1 : %d\n", f_same(sets, 0, 1));

    f_union(sets, 0, 2);
    printf("Set0 == Set2 : %d\n", f_same(sets, 0, 2));

    f_union(sets, 2, 3);
    printf("Set2 == Set3 : %d\n", f_same(sets, 2, 3));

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