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
// int main(void) {
//	DisjointSet ds = { 0 };
//
//	int values[] = { 10, 20, 30, 40, 50, 60 };
//	int n = (int)(sizeof(values) / sizeof(values[0]));
//
//	for (int i = 0; i < n; i++) {
//		makeSet(&ds, values[i]);
//	}
//
//	// Set 1: 10 -> 20 -> 30
//	unionSets(&ds, 10, 20);
//	unionSets(&ds, 10, 30);
//
//	// Set 2: 40 -> 50 -> 60
//	unionSets(&ds, 40, 50);
//	unionSets(&ds, 40, 60);
//
//	printf("Set 1: ");
//	printSet(&ds, 10);
//
//	printf("Set 2: ");
//	printSet(&ds, 40);
//
//	printf("FIND-SET(30): %d\n", findSet(&ds, 30));
//
//	unionSets(&ds, 10, 40);
//
//	printf("After UNION(10, 40): ");
//	printSet(&ds, 10);
//
//	printf("FIND-SET(60): %d\n", findSet(&ds, 60));
//
//	destroyDisjointSet(&ds);
//
//	return 0;
//}

// int main(void)
//{
//	DisjointSetCollection collection;
//	DisjointSetNode *nodes[6];
//	size_t i;
//
//	disjoint_set_collection_init(&collection);
//
//	/* Create six singleton sets: {1}, {2}, ..., {6}. */
//	for (i = 0; i < 6; i++) {
//		nodes[i] = make_set(&collection, (int)i + 1);
//		if (nodes[i] == NULL) {
//			fprintf(stderr, "메모리 할당 실패\n");
//			disjoint_set_collection_destroy(&collection);
//			return EXIT_FAILURE;
//		}
//	}
//
//	printf("[초기 상태]\n");
//	print_all_sets(&collection);
//	print_all_nodes(&collection);
//
//	/* Merge {1} with {2}, {3} with {4}, then merge the two results. */
//	union_sets(&collection, nodes[0], nodes[1]);
//	union_sets(&collection, nodes[2], nodes[3]);
//	union_sets(&collection, nodes[1], nodes[2]);
//
//	printf("\n[Union 이후]\n");
//	print_all_sets(&collection);
//	print_all_nodes(&collection);
//
//	printf("\n1과 4는 같은 집합인가? %s\n",
//		same_set(nodes[0], nodes[3]) ? "예" : "아니오");
//	printf("1과 5는 같은 집합인가? %s\n",
//		same_set(nodes[0], nodes[4]) ? "예" : "아니오");
//
//	printf("\n[노드 3이 속한 집합]\n");
//	print_set(nodes[2]);
//
//	disjoint_set_collection_destroy(&collection);
//	return EXIT_SUCCESS;
// }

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