#include "binary_search_tree.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    BSTElement data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

struct BinarySearchTree {
    BSTNode *root;
};

BSTOrderedSet *bst_create(void)
{
    BSTOrderedSet *bst = malloc(sizeof(*bst));
    if (bst == NULL) {
        return NULL;
    }
    bst->root = NULL;

    return bst;
}
static void subtree_destroy(BSTNode *root)
{
    while (root != NULL) {
        if (root->left != NULL) {
            BSTNode *left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            BSTNode *right = root->right;
            free(root);
            root = right;
        }
    }
}
void bst_destroy(BSTOrderedSet *bst)
{
    if (bst == NULL) {
        return;
    }
    subtree_destroy(bst->root);
    free(bst);
}
static BSTNode *node_create(BSTElement data)
{
    BSTNode *new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}
bool bst_insert(BSTOrderedSet *bst, BSTElement data)
{
    if (bst == NULL) {
        return false;
    }
    BSTNode *parent = NULL;
    BSTNode *current = bst->root;
    while (current != NULL) {
        if (data.key < current->data.key) {
            parent = current;
            current = current->left;
        } else if (data.key > current->data.key) {
            parent = current;
            current = current->right;
        } else {
            current->data = data;
            return true;
        }
    }
    BSTNode *new_node = node_create(data);
    if (new_node == NULL) {
        return false;
    }
    if (parent == NULL) {
        bst->root = new_node;
    } else if (data.key < parent->data.key) {
        parent->left = new_node;
    } else {
        parent->right = new_node;
    }
    return true;
}
static void transplant(BSTOrderedSet *bst, BSTNode *parent, BSTNode *old_child, BSTNode *new_child)
{
    if (parent == NULL) {
        bst->root = new_child;
    } else if (old_child == parent->left) {
        parent->left = new_child;
    } else {
        parent->right = new_child;
    }
}
bool bst_delete(BSTOrderedSet *bst, int key, BSTElement *data)
{
    if (bst == NULL || data == NULL) {
        return false;
    }
    // 1. 삭제할 노드 탐색
    BSTNode *parent = NULL;
    BSTNode *target = bst->root;
    while (target && key != target->data.key) {
        parent = target;
        if (key < target->data.key) {
            target = target->left;
        } else {
            target = target->right;
        }
    }
    if (target == NULL) {
        return false;
    }
    *data = target->data;
    // 2. 자식이 0개 또는 1개인 경우
    if (target->left == NULL || target->right == NULL) {
        BSTNode *child = target->left ? target->left : target->right;
        transplant(bst, parent, target, child);
        free(target);
        return true;
    }
    // 3. 두 자식이 있는 경우: 중위 후계자 탐색
    BSTNode *succ_parent = target;
    BSTNode *succ = target->right;
    while (succ->left != NULL) {
        succ_parent = succ;
        succ = succ->left;
    }
    if (succ_parent != target) {
        transplant(bst, succ_parent, succ, succ->right);
        succ->right = target->right;
    }
    // 4. 후계자를 삭제 위치에 연결
    transplant(bst, parent, target, succ);
    succ->left = target->left;
    free(target);

    return true;
}
bool bst_search(BSTOrderedSet *bst, int key, BSTElement *data)
{
    if (bst == NULL || data == NULL) {
        return false;
    }
    BSTNode *target = bst->root;
    while (target != NULL) {
        if (key == target->data.key) {
            *data = target->data;
            return true;
        } else if (key < target->data.key) {
            target = target->left;
        } else {
            target = target->right;
        }
    }
    return false;
}
static void inorder(BSTNode *node)
{
    if (node == NULL) {
        return;
    }
    inorder(node->left);
    printf("%d ", node->data.key);
    inorder(node->right);
}
void bst_print(BSTOrderedSet *bst)
{
    if (bst == NULL) {
        return;
    }
    inorder(bst->root);
    printf("\n");
}
