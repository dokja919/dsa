#include "disjoint_set_list.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct ListSet ListSet;

typedef struct ListNode {
    LElement element;
    struct ListNode* next;
    ListSet* set;
} Node;

struct ListSet {
    Node* head;
    Node* tail;
    size_t element_size;
};

struct DisjointSetList {
    Node** nodes;
    size_t node_count;
    size_t capacity;
};

LDisjointSet* l_create(size_t capacity)
{
    if (capacity == 0) {
        return NULL;
    }
    LDisjointSet* sets = calloc(1, sizeof(*sets));
    if (sets == NULL) {
        return NULL;
    }
    sets->nodes = calloc(capacity, sizeof(*sets->nodes));
    if (sets->nodes == NULL) {
        free(sets);
        return NULL;
    }
    sets->capacity = capacity;

    return sets;
}
static Node* find_node(LDisjointSet* ds, int key)
{
    if (ds == NULL || ds->nodes == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < ds->node_count; i++) {
        if (ds->nodes[i]->element == key) {
            return ds->nodes[i];
        }
    }
    return NULL;
}
bool l_make_set(LDisjointSet* ds, LElement element)
{
    if (ds == NULL || ds->nodes == NULL ||
        ds->node_count >= ds->capacity) {
        return false;
    }
    if (find_node(ds, element) != NULL) {
        return false;
    }
    Node* new_node = malloc(sizeof(*new_node));
    ListSet* new_set = malloc(sizeof(*new_set));
    if (new_node == NULL || new_set == NULL) {
        free(new_node);
        free(new_set);
        return false;
    }
    new_node->element = element;
    new_node->next = NULL;
    new_node->set = new_set;

    ds->nodes[ds->node_count++] = new_node;

    new_set->head = new_node;
    new_set->tail = new_node;
    new_set->element_size = 1;

    return true;
}
bool l_find_handle(NodeHandle handle, NodeHandle* root_handle_out, LElement* root_element_out)
{
    if (handle == NULL || handle->set == NULL ||
        handle->set->head == NULL) {
        return false;
    }
    Node* root_handle = handle->set->head;
    if (root_handle_out != NULL) {
        *root_handle_out = root_handle;
    }
    if (root_element_out != NULL) {
        *root_element_out = root_handle->element;
    }
    return true;
}
bool l_find(LDisjointSet* ds, int key, NodeHandle* root_handle_out, LElement* root_element_out)
{
    if (ds == NULL) {
        return false;
    }
    Node* handle = find_node(ds, key);
    if (handle == NULL) {
        return false;
    }
    return l_find_handle(handle, root_handle_out, root_element_out);
}
static bool union_nodes(LDisjointSet* ds, Node* node_a, Node* node_b)
{
    if (node_a == NULL || node_b == NULL ||
        node_a->set == NULL || node_b->set == NULL) {
        return false;
    }
    ListSet* set_a = node_a->set;
    ListSet* set_b = node_b->set;
    if (set_a == set_b) {
        return true;
    }
    if (set_a->element_size < set_b->element_size) {
        ListSet* temp = set_a;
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
    set_a->element_size += set_b->element_size;

    free(set_b);

    return true;
}
bool l_union_handles(LDisjointSet* ds, NodeHandle handle_a, NodeHandle handle_b)
{
    if (ds == NULL) {
        return false;
    }
    return union_nodes(ds, handle_a, handle_b);
}
bool l_union(LDisjointSet* ds, int key_a, int key_b)
{
    if (ds == NULL) {
        return false;
    }
    Node* node_a = find_node(ds, key_a);
    Node* node_b = find_node(ds, key_b);

    return union_nodes(ds, node_a, node_b);
}
bool l_are_same_handles(NodeHandle handle_a, NodeHandle handle_b, bool* are_same_out)
{
    if (handle_a == NULL || handle_a->set == NULL || handle_b == NULL || handle_b->set == NULL || are_same_out == NULL) {
        return false;
    }
    *are_same_out = (handle_a->set == handle_b->set);

    return true;
}
bool l_are_same(LDisjointSet* ds, int key_a, int key_b, bool* are_same_out)
{
    if (ds == NULL || are_same_out == NULL) {
        return false;
    }
    Node* node_a = find_node(ds, key_a);
    Node* node_b = find_node(ds, key_b);

    return l_are_same_handles(node_a, node_b, are_same_out);
}
void l_print_set(LDisjointSet* ds, int key)
{
    if (ds == NULL) {
        return;
    }
    Node* node = find_node(ds, key);
    if (node == NULL || node->set == NULL) {
        return;
    }
    Node* current = node->set->head;

    while (current != NULL) {
        printf("%d -> ", current->element);
        current = current->next;
    }
    printf("\n");
}
void l_destroy(LDisjointSet* ds)
{
    if (ds == NULL) {
        return;
    }
    for (size_t i = 0; i < ds->node_count; i++) {
        Node* node = ds->nodes[i];
        if (node == NULL || node->set == NULL) {
            continue;
        }
        ListSet* set = node->set;
        Node* current = set->head;

        while (current != NULL) {
            current->set = NULL;
            current = current->next;
        }
        free(set);
    }
    for (size_t i = 0; i < ds->node_count; i++) {
        free(ds->nodes[i]);
    }
    free(ds->nodes);
    free(ds);
}
