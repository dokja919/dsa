#include "disjoint_set_linked_list.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedListSet LinkedListSet;

typedef struct Node {
    Element element;
    struct Node* next;
    LinkedListSet* owner;
} Node;

struct LinkedListSet {
    Node* head;
    Node* tail;
    size_t size;
    size_t index;
};

struct DisjointSetLinkedList {
    Node** nodes;
    size_t node_count;

    LinkedListSet** sets;
    size_t set_count;

    size_t capacity;
};

LLDisjointSets* ll_init(size_t capacity)
{
    if (capacity == 0) {
        return NULL;
    }
    LLDisjointSets* sets = calloc(1, sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    sets->nodes = calloc(capacity, sizeof(*sets->nodes));
    if (sets->nodes == NULL) {
        free(sets);
        return NULL;
    }
    sets->sets = calloc(capacity, sizeof(*sets->sets));
    if (sets->sets == NULL) {
        free(sets);
        free(sets->nodes);
        return NULL;
    }
    sets->capacity = capacity;

    return sets;
}
static Node* get_node(LLDisjointSets* sets, int key)
{
    if (sets == NULL || sets->nodes == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < sets->node_count; i++) {
        if (sets->nodes[i]->element == key) {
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
    new_node->element = element;
    new_node->next = NULL;
    new_node->owner = new_set;

    new_set->head = new_node;
    new_set->tail = new_node;
    new_set->size = 1;

    sets->nodes[sets->node_count++] = new_node;
    sets->sets[sets->set_count++] = new_set;

    return true;
}
bool ll_find_handle(NodeHandle handle, NodeHandle* repr_handle_out, Element* repr_element_out)
{
    if (handle == NULL || handle->owner == NULL ||
        handle->owner->head) {
        return false;
    }
    Node* repr_handle = handle->owner->head;
    if (repr_handle_out != NULL) {
        *repr_handle_out = repr_handle;
    }
    if (repr_element_out != NULL) {
        *repr_element_out = repr_handle->element;
    }
    return true;
}
bool ll_find(LLDisjointSets* sets, int key, NodeHandle* repr_handle_out, Element* repr_element_out)
{
    if (sets == NULL) {
        return false;
    }
    Node* handle = get_node(sets, key);
    if (handle == NULL) {
        return false;
    }
    return ll_find_handle(handle, repr_handle_out, repr_element_out);
}
static bool union_nodes(LLDisjointSets* sets, Node* node_a, Node* node_b)
{
    if (node_a == NULL || node_b == NULL ||
        node_a->owner == NULL || node_b->owner == NULL) {
        return false;
    }
    LinkedListSet* set_a = node_a->owner;
    LinkedListSet* set_b = node_b->owner;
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
        current->owner = set_a;
        current = current->next;
    }
    if (set_a->tail != NULL) {
        set_a->tail->next = set_b->head;
    }
    set_a->tail = set_b->tail;
    set_a->size += set_b->size;

    size_t index = set_b->index;
    size_t last_index = sets->set_count - 1;

    if (index != last_index) {
        LinkedListSet* last_set = sets->sets[last_index];

        sets->sets[index] = last_set;
        last_set->index = index;
    }
    sets->sets[last_index] = NULL;

    sets->set_count--;

    free(set_b);

    return true;
}
bool ll_union_handles(NodeHandle handle_a, NodeHandle handle_b)
{
    return union_nodes(handle_a, handle_b);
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
    return union_nodes(node_a, node_b);
}
bool ll_are_same_handles(NodeHandle handle_a, NodeHandle handle_b, bool* same_out)
{
    if (handle_a == NULL || handle_a->owner == NULL || handle_b == NULL || handle_b->owner == NULL || same_out == NULL) {
        return false;
    }
    *same_out = (handle_a->owner == handle_b->owner);

    return true;
}
bool ll_are_same(LLDisjointSets* sets, int key_a, int key_b, bool* same_out)
{
    if (sets == NULL || same_out == NULL) {
        return false;
    }
    Node* node_a = get_node(sets, key_a);
    Node* node_b = get_node(sets, key_b);

    return ll_are_same_handles(node_a, node_b, same_out);
}
size_t ll_element_size(LinkedListSet* set)
{
    return set == NULL ? 0 : set->size;
}
size_t ll_set_size(LLDisjointSets* sets)
{
    return sets == NULL ? 0 : sets->set_count;
}
void ll_print_set(LLDisjointSets* sets, int key)
{
    if (sets == NULL) {
        return;
    }
    Node* node = get_node(sets, key);
    if (node == NULL || node->owner == NULL) {
        return;
    }
    Node* current = node->owner->head;

    while (current != NULL) {
        printf("%d -> ", current->element);
        current = current->next;
    }
    printf("\n");
}
void ll_print_all(LLDisjointSets* sets)
{
    if (sets == NULL) {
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
            printf("%d ", current->element);
            current = current->next;
        }
        printf("}\n");
    }
}
void ll_destroy(LLDisjointSets* sets)
{
    if (sets == NULL) {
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
