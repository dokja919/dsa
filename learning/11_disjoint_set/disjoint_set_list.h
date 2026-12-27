#ifndef DISJOINT_SET_LIST_H
#define DISJOINT_SET_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int LElement;
typedef struct ListNode* NodeHandle;
typedef struct DisjointSetList LDisjointSet;

LDisjointSet* l_create(size_t set_count);
bool l_make_set(LDisjointSet* sets, LElement element);
bool l_find_handle(NodeHandle handle, NodeHandle* root_handle_out, LElement* root_element_out);
bool l_find(LDisjointSet* sets, int key, NodeHandle* root_handle_out, LElement* root_element_out);
bool l_union_handles(LDisjointSet* sets, NodeHandle handle_a, NodeHandle handle_b);
bool l_union(LDisjointSet* sets, int key_a, int key_b);
bool l_are_same_handles(NodeHandle handle_a, NodeHandle handle_b, bool* are_same_out);
bool l_are_same(LDisjointSet* sets, int key_a, int key_b, bool* are_same_out);
void l_print_set(LDisjointSet* sets, int key);
void l_destroy(LDisjointSet* sets);

#endif