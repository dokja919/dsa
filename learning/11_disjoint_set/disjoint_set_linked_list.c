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

// bool ll_init1(DisjointSetLinkedList1* collection, size_t element_count)
//{
//     if (collection == NULL) {
//         return false;
//     }
//
//     collection->nodes = NULL;
//     collection->capacity = 0;
//     collection->node_count = 0;
//     collection->set_count = 0;
//
//     if (element_count == 0) {
//         return true;
//     }
//
//     collection->nodes = calloc(element_count, sizeof(*collection->nodes));
//     if (collection->nodes == NULL) {
//         return false;
//     }
//
//     collection->capacity = element_count;
//
//     for (size_t i = 0; i < element_count; i++) {
//         if (!ll_make_set1(collection, i)) {
//             ll_destroy1(collection);
//             return false;
//         }
//     }
//
//     return true;
// }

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
    if (sets == NULL || sets->nodes == NULL) {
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
    if (sets == NULL) {
        return false;
    }
    Node* node = get_node(sets, key);
    if (node == NULL || node->set == NULL) {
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
static void remove_set(LLDisjointSets* sets, LinkedListSet* target)
{
    for (size_t i = 0; i < sets->set_count; i++) {
        if (sets->sets[i] == target) {
            for (size_t j = i; j < sets->set_count - 1; j++) {
                sets->sets[j] = sets->sets[j + 1];
            }
            sets->set_count--;
            return;
        }
    }
}
bool ll_union(LLDisjointSets* sets, int key_a, int key_b)
{
    if (sets == NULL) {
        return false;
    }
    Node* node_a = get_node(sets, key_a);
    Node* node_b = get_node(sets, key_b);
    if (node_a == NULL || node_b == NULL) {
        return false;
    }
    LinkedListSet* set_a = node_a->set;
    LinkedListSet* set_b = node_b->set;
    if (set_a == set_b) {
        return false;
    }
    if (set_a->size < set_b->size) {
        LinkedListSet* temp = set_a;
        set_a = set_b;
        set_b = temp;
    }
    Node* current = set_b->head;

    while (current != NULL) {
        current->set = set_a;
        current = current->next;
    }
    if (set_a->tail != NULL) {
        set_a->tail->next = set_b->head;
    }
    set_a->tail = set_b->tail;
    set_a->size += set_b->size;

    remove_set(sets, set_b);
    free(set_b);

    return true;
}

bool ll_is_same(LLDisjointSets* sets, size_t key_a, size_t key_b, bool* same)
{
    if (sets == NULL) {
        return false;
    }
    *same = (&sets->sets[key_a] == &sets->sets[key_b]);

    return true;
}
bool ll_is_same(LLDisjointSets* collection, size_t value_a, size_t value_b)
{
    LinkedListSet1* set_a = ll_find1(collection, value_a);
    LinkedListSet1* set_b = ll_find1(collection, value_b);

    if (set_a == NULL || set_b == NULL) {
        return false;
    }

    return set_a == set_b;
}
size_t ll_size1(const DisjointSetLinkedList1* collection, size_t value)
{
    LinkedListSet1* set = ll_find1(collection, value);
    return set == NULL ? 0 : set->size;
}

void ll_print_set(LLDisjointSets* sets, int x)
{
    if (sets == NULL || sets->nodes == NULL) {
        return;
    }
    Node* node = get_node(sets, x);
    if (node == NULL || node->set) {
        return;
    }
    Node* current = node->set->head;

    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");

    // for (size_t i = 0; i < sets->set_count; i++) {
    //     if (sets->nodes[i].target->head == &sets->nodes[i]) {
    //         Node* current = sets->nodes[i].target->head;

    //        printf("{ ");

    //        while (current != NULL) {
    //            printf("%zu ", current->data);
    //            current = current->next;

    //            printf("}\n");
    //        }
    //    }
    //}
}
void ll_destroy(LLDisjointSets* sets)
{
    if (sets == NULL || sets->nodes == NULL || sets->sets) {
        return;
    }
    for (size_t i = 0; i < sets->node_count; i++) {
        free(sets->nodes[i]);
    }

    for (size_t i = 0; i < sets->set_count; i++) {
        free(sets->sets[i]);
    }
    free(sets->nodes);
    free(sets->sets);
}
