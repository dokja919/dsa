#include "disjoint_set_linked_list.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedListSet LinkedListSet;

typedef struct Node {
    Element data;
    struct Node* next;
    LinkedListSet* set;
} Node;

struct LinkedListSet {
    Node* head;
    Node* tail;
    size_t size;
};

struct DisjointSetLinkedList {
    Node** nodes;
    size_t node_count;

    LinkedListSet** sets;
    size_t set_count;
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

static Node* get_node(LLDisjointSets* sets, int key)
{
    if (sets == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < sets->node_count; i++) {
        if (sets->nodes[i]->data == key) {
            return sets->nodes[i];
        }
    }
    return NULL;
}
bool ll_make_set(LLDisjointSets* sets, Element element)
{
    if (sets == NULL || sets->nodes == NULL || sets->sets == NULL) {
        return false;
    }
    if (get_node(sets, element) != NULL) {
        return false;
    }
    Node* new_node = malloc(sizeof(*new_node));
    LinkedListSet* new_set = malloc(sizeof(*new_set));
    if (new_node == NULL || new_set == NULL) {
        free(new_node);
        free(new_set);
        return false;
    }
    new_node->data = element;
    new_node->set = new_set;
    new_node->next = false;

    new_set->head = new_node;
    new_set->tail = new_node;
    new_set->size = 1;

    sets->nodes[sets->node_count++] = new_node;
    sets->sets[sets->set_count++] = new_set;

    return true;
}
bool ll_find(LLDisjointSets* sets, int key, Iter* iter_out, Element* element_out)
{
    if (sets == NULL || sets->nodes == NULL) {
        return false;
    }
    Node* node = get_node(sets, key);
    if (node == NULL) {
        return false;
    }
    Iter iter = node->set->head;
    if (iter_out != NULL) {
        *iter_out = iter;
    }
    if (element_out != NULL) {
        *element_out = iter->data;
    }
    return true;
}
// bool ll_find(LLDisjointSets* sets, Iter iter, Iter* iter_out, Item* data_out){
//
//
// }
Node* ll_union(LLDisjointSets* sets, size_t index_1, size_t index_2)
{
    if (sets == NULL || index_1 >= sets->set_count || index_2 >= sets->set_count) {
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
    for (size_t i = 0; i < sets->set_count; i++) {
        if (sets->nodes[i].set->head == &sets->nodes[i]) {
            Node* current = sets->nodes[i].set->head;

            printf("{ ");

            while (current != NULL) {
                printf("%zu ", current->data);
                current = current->next;

                printf("}\n");
            }
        }
    }
}
bool ll_is_same(LLDisjointSets* sets, size_t index_1, size_t index_2, bool* same)
{
    if (sets == NULL || index_1 >= sets->set_count || index_2 >= sets->set_count) {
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
