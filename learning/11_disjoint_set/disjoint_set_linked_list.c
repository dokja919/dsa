#include "disjoint_set_linked_list.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedListSet LinkedListSet;

typedef struct Node {
    size_t index;
    LinkedListSet* set;
    struct Node* next;
} Node;

struct LinkedListSet {
    Node* head;
    Node* tail;
    size_t size;
};

struct DisjointSetLinkedList {
    Node* nodes;
    size_t capacity;
    LinkedListSet* sets; // 필요한가?
};

// LLDisjointSets* ll_create(size_t size)
//{
//     LLDisjointSets* sets = malloc(sizeof(*sets));
//     if (sets == NULL) {
//         return NULL;
//     }
//     sets->nodes = NULL;
//     sets->sets = NULL;
//     sets->size = 0;
//
//     sets->nodes = calloc(size, sizeof(*sets->nodes));
//     sets->sets = calloc(size, sizeof(*sets->sets));
//     if (sets->nodes == NULL || sets->sets == NULL) {
//         free(sets->nodes);
//         free(sets->sets);
//         return false;
//     }
//     for (size_t i = 0; i < size; i++) {
//         sets->nodes[i].data = i;
//         sets->nodes[i].next = NULL;
//         sets->nodes[i].set = &sets->sets[i];
//
//         sets->sets[i].head = &sets->nodes[i];
//         sets->sets[i].tail = &sets->nodes[i];
//         sets->sets[i].size = 1;
//     }
//     sets->size = size;
//
//     return true;
// }
static Node* node_create(LinkedListSet* set, size_t index)
{
    if (set == NULL) {
        return NULL;
    }
    Node* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->index = index;
    new_node->set = set;
    new_node->next = NULL;

    return new_node;
}
Node* ll_make_set(size_t index)
{
    Node* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    LinkedListSet* new_set = malloc(sizeof(*new_set));
    if (new_set == NULL) {
        free(new_node);
        return NULL;
    }
    new_node->index = index;
    new_node->set = new_set;
    new_node->next = NULL;

    new_set->head = new_node;
    new_set->tail = new_node;
    new_set->size = 1;

    return new_node;
}
Node* ll_find(LLDisjointSets* sets, size_t index) // return Item?
{
    if (sets == NULL || index < 0 || index >= sets->capacity) {
        return NULL;
    }
    return sets->nodes[index].set->head;
    // return sets->sets[index]->head;
}
static void append_set(LinkedListSet* first, LinkedListSet* second) //// 제거
{
    Node* current;

    if (first == NULL || second == NULL ||
        first->size == 0 || second->size == 0) {
        return;
    }
    current = first->head;
    while (current != NULL) {
        current->set = second;
        current = current->next;
    }
    second->tail->next = first->head;
    second->tail = first->tail;
    second->size += first->size;
    free(first);
}
Node* ll_union(LLDisjointSets* sets, size_t index_1, size_t index_2)
{
    if (sets == NULL || index_1 >= sets->capacity || index_2 >= sets->capacity) {
        return false;
    }
    LinkedListSet* set_1 = &sets->sets[index_1];
    LinkedListSet* set_2 = &sets->sets[index_2];

    if (set_1 == set_2) {
        return false;
    }
    if (set_1->size < set_2->size) {
        LinkedListSet* temp = set_1;
        set_1 = set_2;
        set_2 = temp;
    }
    set_1->tail->next = set_2->head;
    set_1->tail = set_2->tail;
    set_1->size += set_2->size;

    Node* current = set_2->head;

    while (current != NULL) {
        current->set = set_1;
        current = current->next;
    }
    set_2->head = NULL;
    set_2->tail = NULL;
    set_2->size = 0;
    // free(set_2);

    return true;
}
void ll_print(LLDisjointSets* sets)
{
    if (sets == NULL) {
        return;
    }
    for (size_t i = 0; i < sets->capacity; i++) {
        if (sets->nodes[i].set->head == &sets->nodes[i]) {
            Node* current = sets->nodes[i].set->head;

            printf("{ ");

            while (current != NULL) {
                printf("%zu ", current->index);
                current = current->next;

                printf("}\n");
            }
        }
    }
}
bool ll_is_same(LLDisjointSets* sets, size_t index_1, size_t index_2, bool* same)
{
    if (sets == NULL || index_1 >= sets->capacity || index_2 >= sets->capacity) {
        return false;
    }
    *same = (&sets->sets[index_1] == &sets->sets[index_2]);

    return true;
}
void ll_destroy(LLDisjointSets* sets)
{
    if (sets == NULL) {
        return;
    }
    free(sets->nodes);
    free(sets->sets);
}
