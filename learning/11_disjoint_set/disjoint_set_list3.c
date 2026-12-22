#include <stdio.h>
#include <stdlib.h>

typedef struct Set3 Set3;

typedef struct Node3 {
    int val;
    struct Node3* next;
    Set3* itemPtr;
} Node3;

struct Set3 {
    Node3* head;
    Node3* tail;
    size_t size;
};

typedef struct {
    Node3** nodes;
    Set3** sets;
    int count;
    int setCount;
} DisjointSetLinkedList3;

// Find the node corresponding to element x.
Node3* getNode(DisjointSetLinkedList3* ds, int x)
{
    for (int i = 0; i < ds->count; i++) {
        if (ds->nodes[i]->val == x) {
            return ds->nodes[i];
        }
    }
    return NULL;
}

// Create a singleton set containing x.
void makeSet(DisjointSetLinkedList3* ds, int x)
{
    if (getNode(ds, x) != NULL) {
        return;
    }

    Node3* node = (Node3*)malloc(sizeof(Node3));
    Set3* set = (Set3*)malloc(sizeof(Set3));

    if (node == NULL || set == NULL) {
        free(node);
        free(set);
        fprintf(stderr, "Memory allocation failed.\n");
        return;
    }

    node->val = x;
    node->next = NULL;
    node->itemPtr = set;

    set->head = node;
    set->tail = node;
    set->size = 1;

    ds->nodes[ds->count++] = node;
    ds->sets[ds->setCount++] = set;
}

// Return the representative of the set containing x.
int findSet(DisjointSetLinkedList3* ds, int x)
{
    Node3* node = getNode(ds, x);

    if (node == NULL) {
        return -1;
    }

    return node->itemPtr->head->val;
}

// Remove a SetObject pointer from the active-set array.
void removeSetObject(DisjointSetLinkedList3* ds, Set3* set)
{
    for (int i = 0; i < ds->setCount; i++) {
        if (ds->sets[i] == set) {
            for (int j = i; j < ds->setCount - 1; j++) {
                ds->sets[j] = ds->sets[j + 1];
            }
            ds->setCount--;
            return;
        }
    }
}

// Merge the sets containing x and y using Union by Size.
void unionSets(DisjointSetLinkedList3* ds, int x, int y)
{
    Node3* node1 = getNode(ds, x);
    Node3* node2 = getNode(ds, y);

    if (node1 == NULL || node2 == NULL) {
        return;
    }

    Set3* set1 = node1->itemPtr;
    Set3* set2 = node2->itemPtr;

    if (set1 == set2) {
        return;
    }

    // Keep set1 as the larger set.
    if (set1->size < set2->size) {
        Set3* temp = set1;
        set1 = set2;
        set2 = temp;
    }

    // Update the itemPtr of every node in the smaller set.
    Node3* curr = set2->head;
    while (curr != NULL) {
        curr->itemPtr = set1;
        curr = curr->next;
    }

    // Append the smaller list to the larger list.
    set1->tail->next = set2->head;
    set1->tail = set2->tail;
    set1->size += set2->size;

    // Remove and free the obsolete set object.
    removeSetObject(ds, set2);
    free(set2);
}

// Print the set containing x.
void printSet(DisjointSetLinkedList3* ds, int x)
{
    Node3* node = getNode(ds, x);

    if (node == NULL) {
        printf("Element %d not found.\n", x);
        return;
    }

    Node3* curr = node->itemPtr->head;
    while (curr != NULL) {
        printf("%d -> ", curr->val);
        curr = curr->next;
    }
    printf("NULL\n");
}

// Free all allocated nodes and active set objects.
void destroyDisjointSet(DisjointSetLinkedList3* ds)
{
    for (int i = 0; i < ds->count; i++) {
        free(ds->nodes[i]);
        ds->nodes[i] = NULL;
    }

    for (int i = 0; i < ds->setCount; i++) {
        free(ds->sets[i]);
        ds->sets[i] = NULL;
    }

    ds->count = 0;
    ds->setCount = 0;
}
//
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
