#ifndef DISJOINT_SET_LIST_H
#define DISJOINT_SET_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int LElement;
typedef struct ListNode* NodeHandle;
typedef struct DisjointSetList LDisjointSet;

LDisjointSet* l_create(size_t capacity);
bool l_make_set(LDisjointSet* ds, LElement element);
bool l_find_handle(NodeHandle handle, NodeHandle* root_handle_out, LElement* root_element_out);
bool l_find(LDisjointSet* ds, int key, NodeHandle* root_handle_out, LElement* root_element_out);
bool l_union_handles(LDisjointSet* ds, NodeHandle handle_a, NodeHandle handle_b);
bool l_union(LDisjointSet* ds, int key_a, int key_b);
bool l_are_same_handles(NodeHandle handle_a, NodeHandle handle_b, bool* are_same_out);
bool l_are_same(LDisjointSet* ds, int key_a, int key_b, bool* are_same_out);
void l_print_set(LDisjointSet* ds, int key);
void l_destroy(LDisjointSet* ds);

#endif