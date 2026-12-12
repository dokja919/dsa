#include "binary_search_tree.h"
#include "heap.h"
#include <stddef.h>
#include <stdio.h>

void bst_test(void)
{
    BSTOrderedSet* set = bst_create();
    if (set == NULL) {
        return;
    }
    int keys[] = { 10, 20, 30, 40, 50, 25 };
    BSTElement data;

    for (size_t i = 0; i < 6; i++) {
        data.key = keys[i];
        bst_insert(set, data);
    }
    bst_print(set);

    if (bst_search(set, 40, &data)) {
        printf("key: %d\n", data.key);
    }
    printf("after removing 30: ");
    bst_delete(set, 30, &data);
    bst_print(set);

    bst_destroy(set);
}
void heap_test(void)
{
    PriorityQueue* pq = heap_create();
    if (pq == NULL) {
        return;
    }
    int priorities[] = { 30, 10, 50, 20, 40, 60, 15, 70, 5, 80, 35, 90 };
    size_t count = sizeof(priorities) / sizeof(priorities[0]);

    HeapElement data;

    printf("--- Push ---\n");
    for (size_t i = 0; i < count; i++) {
        data.priority = priorities[i];
        heap_push(pq, data);
        printf("Push: %d\n", priorities[i]);
    }
    printf("Heap size: %zu\n", heap_size(pq));

    printf("\n--- Peek ---\n");
    if (heap_peek(pq, &data)) {
        printf("Top priority: %d\n", data.priority);
    }
    printf("\n--- Pop ---\n");
    while (!heap_is_empty(pq)) {
        if (heap_pop(pq, &data)) {
            printf("Pop: %d\n", data.priority);
        } else {
            break;
        }
    }
    printf("\nHeap size: %zu\n", heap_size(pq));
    heap_destroy(pq);
}
int main(void)
{
    int os_number = 1;

    switch (os_number) {
    case 0:
        bst_test();
        break;
    case 1:
        heap_test();
        break;
    }
    return 0;
}
