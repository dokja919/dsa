#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct DisjointSet DisjointSet;

typedef struct DisjointSetNode {
    int data;
    struct DisjointSetNode* next;
    DisjointSet* set;
} DisjointSetNode;

struct DisjointSet {
    DisjointSetNode* head;
    DisjointSetNode* tail;
    size_t size;
    size_t collection_index; /* index of this set in collection->sets[] */
};

typedef struct DisjointSetCollection {
    DisjointSetNode** nodes;
    size_t node_count;
    size_t nodes_capacity;

    DisjointSet** sets;
    size_t set_count;
    size_t sets_capacity;
} DisjointSetCollection;

static int reserve_nodes(DisjointSetCollection* collection)
{
    DisjointSetNode** new_nodes;
    size_t new_capacity;

    if (collection->node_count < collection->nodes_capacity) {
        return 1;
    }

    if (collection->nodes_capacity == 0) {
        new_capacity = 4;
    } else {
        if (collection->nodes_capacity > SIZE_MAX / 2) {
            return 0;
        }
        new_capacity = collection->nodes_capacity * 2;
    }

    if (new_capacity > SIZE_MAX / sizeof(*new_nodes)) {
        return 0;
    }

    new_nodes = realloc(collection->nodes,
                        new_capacity * sizeof(*new_nodes));
    if (new_nodes == NULL) {
        return 0;
    }

    collection->nodes = new_nodes;
    collection->nodes_capacity = new_capacity;
    return 1;
}

static int reserve_sets(DisjointSetCollection* collection)
{
    DisjointSet** new_sets;
    size_t new_capacity;

    if (collection->set_count < collection->sets_capacity) {
        return 1;
    }

    if (collection->sets_capacity == 0) {
        new_capacity = 4;
    } else {
        if (collection->sets_capacity > SIZE_MAX / 2) {
            return 0;
        }
        new_capacity = collection->sets_capacity * 2;
    }

    if (new_capacity > SIZE_MAX / sizeof(*new_sets)) {
        return 0;
    }

    new_sets = realloc(collection->sets,
                       new_capacity * sizeof(*new_sets));
    if (new_sets == NULL) {
        return 0;
    }

    collection->sets = new_sets;
    collection->sets_capacity = new_capacity;
    return 1;
}

/* ---------- Collection management ---------- */

void disjoint_set_collection_init(DisjointSetCollection* collection)
{
    if (collection == NULL) {
        return;
    }

    collection->nodes = NULL;
    collection->node_count = 0;
    collection->nodes_capacity = 0;

    collection->sets = NULL;
    collection->set_count = 0;
    collection->sets_capacity = 0;
}

/*
 * Create a singleton set containing x.
 * Register its node in nodes[] and its set in sets[].
 * Return the new node, or NULL on failure.
 */
DisjointSetNode* make_set(DisjointSetCollection* collection, int x)
{
    DisjointSetNode* node;
    DisjointSet* set;

    if (collection == NULL) {
        return NULL;
    }

    /* Reserve both arrays before changing either element count. */
    if (!reserve_nodes(collection) || !reserve_sets(collection)) {
        return NULL;
    }

    node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }

    set = malloc(sizeof(*set));
    if (set == NULL) {
        free(node);
        return NULL;
    }

    node->data = x;
    node->next = NULL;
    node->set = set;

    set->head = node;
    set->tail = node;
    set->size = 1;
    set->collection_index = collection->set_count;

    collection->nodes[collection->node_count++] = node;
    collection->sets[collection->set_count++] = set;

    return node;
}

/* Return the representative node (the head) of x's set. */
DisjointSetNode* find_set(DisjointSetNode* x)
{
    if (x == NULL || x->set == NULL) {
        return NULL;
    }

    return x->set->head;
}

/*
 * Unite the sets containing x and y, appending the smaller list to the larger.
 * nodes[] is unchanged. The absorbed set is removed from sets[].
 *
 * Return values:
 *   1  sets were merged
 *   0  x and y were already in the same set
 *  -1  invalid input or a node/set not registered in collection
 */
int union_sets(DisjointSetCollection* collection,
               DisjointSetNode* x,
               DisjointSetNode* y)
{
    DisjointSet* x_set;
    DisjointSet* y_set;
    DisjointSet* small;
    DisjointSet* large;
    DisjointSetNode* current;
    size_t small_index;
    size_t last_index;

    if (collection == NULL || x == NULL || y == NULL ||
        x->set == NULL || y->set == NULL) {
        return -1;
    }

    x_set = x->set;
    y_set = y->set;

    /* Validate membership in this collection in O(1). */
    if (x_set->collection_index >= collection->set_count ||
        collection->sets[x_set->collection_index] != x_set ||
        y_set->collection_index >= collection->set_count ||
        collection->sets[y_set->collection_index] != y_set) {
        return -1;
    }

    if (x_set == y_set) {
        return 0;
    }

    /* Weighted union: append the smaller list to the larger list. */
    if (x_set->size <= y_set->size) {
        small = x_set;
        large = y_set;
    } else {
        small = y_set;
        large = x_set;
    }
    small_index = small->collection_index;

    /* Update the set pointer of every node in the smaller list. */
    for (current = small->head; current != NULL; current = current->next) {
        current->set = large;
    }

    /* Append the smaller linked list to the end of the larger list. */
    large->tail->next = small->head;
    large->tail = small->tail;
    large->size += small->size;

    /* Remove the absorbed set from sets[] using O(1) swap-and-pop. */
    last_index = collection->set_count - 1;
    if (small_index != last_index) {
        DisjointSet* moved_set = collection->sets[last_index];
        collection->sets[small_index] = moved_set;
        moved_set->collection_index = small_index;
    }
    collection->set_count--;

    free(small);
    return 1;
}

/* Return nonzero when x and y belong to the same set. */
int same_set(const DisjointSetNode* x, const DisjointSetNode* y)
{
    if (x == NULL || y == NULL || x->set == NULL || y->set == NULL) {
        return 0;
    }

    return x->set == y->set;
}

/* ---------- Iteration / display ---------- */

/* Print every element in the set containing x. */
void print_set(const DisjointSetNode* x)
{
    const DisjointSetNode* current;

    if (x == NULL || x->set == NULL) {
        printf("(invalid set)\n");
        return;
    }

    for (current = x->set->head; current != NULL; current = current->next) {
        printf("%d ", current->data);
    }
    printf("\n");
}

/* Iterate over sets[] and print every currently existing set. */
void print_all_sets(const DisjointSetCollection* collection)
{
    size_t i;

    if (collection == NULL) {
        return;
    }

    printf("현재 집합 수: %zu\n", collection->set_count);

    for (i = 0; i < collection->set_count; i++) {
        const DisjointSet* set = collection->sets[i];
        const DisjointSetNode* current;

        printf("Set %zu (size=%zu, representative=%d): ",
               i + 1, set->size, set->head->data);

        for (current = set->head; current != NULL; current = current->next) {
            printf("%d ", current->data);
        }
        printf("\n");
    }
}

/* Iterate over nodes[] and print every element with its current set. */
void print_all_nodes(const DisjointSetCollection* collection)
{
    size_t i;

    if (collection == NULL) {
        return;
    }

    printf("전체 노드 수: %zu\n", collection->node_count);

    for (i = 0; i < collection->node_count; i++) {
        const DisjointSetNode* node = collection->nodes[i];

        printf("Node %d -> representative %d\n",
               node->data, node->set->head->data);
    }
}

/* ---------- Memory management ---------- */

/*
 * Free all nodes, all currently active sets, and both dynamic arrays.
 * Nodes are freed through nodes[] exactly once; sets through sets[].
 */
void disjoint_set_collection_destroy(DisjointSetCollection* collection)
{
    size_t i;

    if (collection == NULL) {
        return;
    }

    for (i = 0; i < collection->node_count; i++) {
        free(collection->nodes[i]);
    }

    for (i = 0; i < collection->set_count; i++) {
        free(collection->sets[i]);
    }

    free(collection->nodes);
    free(collection->sets);

    collection->nodes = NULL;
    collection->node_count = 0;
    collection->nodes_capacity = 0;

    collection->sets = NULL;
    collection->set_count = 0;
    collection->sets_capacity = 0;
}

/* ---------- Example ---------- */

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
