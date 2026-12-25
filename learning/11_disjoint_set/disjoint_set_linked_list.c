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

    size_t capacity;
};

bool ll_init(LLDisjointSets* sets, size_t capacity)
{
    if (sets == NULL || capacity == 0) {
        return false;
    }

    sets->nodes = malloc(capacity * sizeof(*sets->nodes));
    if (sets->nodes == NULL) {
        return false;
    }
    sets->sets = malloc(capacity * sizeof(*sets->sets));
    if (sets->sets == NULL) {
        free(sets->nodes);
        sets->nodes = NULL;
        return false;
    }
    sets->node_count = 0;
    sets->set_count = 0;
    sets->capacity = capacity;

    return true;
}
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
    if (sets == NULL || sets->nodes == NULL ||
        sets->sets == NULL || sets->node_count >= sets->capacity) {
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
    new_node->next = NULL;
    new_node->set = new_set;

    new_set->head = new_node;
    new_set->tail = new_node;
    new_set->size = 1;

    sets->nodes[sets->node_count++] = new_node;
    sets->sets[sets->set_count++] = new_set;

    return true;
}
bool ll_find_iter(Iter iter, Iter* iter_out, Element* element_out)
{
    if (iter == NULL || iter->set == NULL) {
        return false;
    }
    Iter head = iter->set->head;
    if (iter_out != NULL) {
        *iter_out = head;
    }
    if (element_out != NULL) {
        *element_out = head->data;
    }
    return true;
}
bool ll_find(LLDisjointSets* sets, int key, Iter* iter_out, Element* element_out)
{
    if (sets == NULL) {
        return false;
    }
    Node* node = get_node(sets, key);

    return ll_find_iter(node, iter_out, element_out);
}
bool ll_union_iter()
{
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

    set_b->head = NULL;
    set_b->tail = NULL;
    set_b->size = 0;

    sets->set_count--;

    return true;
}
bool ll_are_same_iter(Iter iter_a, Iter iter_b, bool* same)
{
    if (iter_a == NULL || iter_a->set == NULL || iter_b == NULL || iter_b->set == NULL) {
        return false;
    }
    *same = (iter_a->set == iter_b->set);

    return true;
}
bool ll_are_same(LLDisjointSets* sets, int key_a, int key_b, bool* same)
{
    if (sets == NULL) {
        return false;
    }
    Node* node_a = get_node(sets, key_a);
    Node* node_b = get_node(sets, key_b);

    return ll_are_same_iter(node_a, node_b, same);
}
// size_t ll_size1(const DisjointSetLinkedList1* sets, size_t value)
//{
//     LinkedListSet1* set = ll_find1(sets, value);
//     return set == NULL ? 0 : set->size;
// }

void ll_print_set(LLDisjointSets* sets, int key)
{
    if (sets == NULL) {
        return;
    }
    Node* node = get_node(sets, key);
    if (node == NULL || node->set == NULL) {
        return;
    }
    Node* current = node->set->head;

    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("\n");
}
void ll_print(LLDisjointSets* sets)
{
    if (sets == NULL || sets->sets == NULL) {
        return;
    }
    for (size_t i = 0; i < sets->set_count; i++) {
        LinkedListSet* set = sets->sets[i];
        if (set->size == 0) {
            continue;
        }
        Node* current = set->head;

        printf("{ ");

        while (current != NULL) {
            printf("%zu ", current->data);
            current = current->next;

            printf("}\n");
        }
    }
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

    sets->nodes = NULL;
    sets->node_count = 0;
    sets->sets = NULL;
    sets->set_count = 0;
    sets->capacity = 0;
}
