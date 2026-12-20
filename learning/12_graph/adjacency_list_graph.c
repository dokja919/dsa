#include "adjacency_list_graph.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ALNode {
    size_t neighbor;
    struct ALNode* next;
} ALNode;

struct AdjacencyListGraph {
    struct ALNode** heads;
    size_t vertex_count;
    bool is_directed;
};

ALGraph* al_create(size_t vertex_count, bool is_directed)
{
    ALGraph* graph = malloc(sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }
    if (vertex_count == 0) {
        vertex_count = 1;
    }
    graph->heads = calloc(vertex_count, sizeof(ALNode*));
    if (graph->heads == NULL) {
        free(graph);
        return NULL;
    }
    graph->vertex_count = vertex_count;
    graph->is_directed = is_directed;

    return graph;
}
static ALNode* node_create(size_t neighbor)
{
    ALNode* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->neighbor = neighbor;
    new_node->next = NULL;

    return new_node;
}
static bool contains(ALNode* head, size_t neighbor)
{
    for (ALNode* current = head; current != NULL; current = current->next) {
        if (current->neighbor == neighbor) {
            return true;
        }
    }
    return false;
}
bool al_add_edge(ALGraph* graph, size_t vertex_1, size_t vertex_2)
{
    if (graph == NULL || vertex_1 >= graph->vertex_count || vertex_2 >= graph->vertex_count) {
        return false;
    }
    if (contains(graph->heads[vertex_1], vertex_2)) {
        return false;
    }
    ALNode* forward_node = node_create(vertex_2);
    if (forward_node == NULL) {
        return false;
    }
    ALNode* reverse_node = NULL;
    if (!graph->is_directed && vertex_1 != vertex_2) {
        reverse_node = node_create(vertex_1);

        if (reverse_node == NULL) {
            free(forward_node);
            return false;
        }
    }
    forward_node->next = graph->heads[vertex_1];
    graph->heads[vertex_1] = forward_node;

    if (reverse_node != NULL) {
        reverse_node->next = graph->heads[vertex_2];
        graph->heads[vertex_2] = reverse_node;
    }
    return true;
}
static bool remove_directed_edge(ALNode** head, size_t neighbor)
{
    if (head == NULL || *head == NULL) {
        return false;
    }
    ALNode* prev = NULL;
    ALNode* current = *head;

    while (current != NULL && current->neighbor != neighbor) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        return false;
    }
    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }
    free(current);

    return true;
}
bool al_remove_edge(ALGraph* graph, size_t vertex_1, size_t vertex_2)
{
    if (graph == NULL || vertex_1 >= graph->vertex_count || vertex_2 >= graph->vertex_count) {
        return false;
    }
    if (remove_directed_edge(&graph->heads[vertex_1], vertex_2) == false) {
        return false;
    }
    if (!graph->is_directed && vertex_1 != vertex_2) {
        remove_directed_edge(&graph->heads[vertex_2], vertex_1);
    }
    return true;
}
void al_print(ALGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    printf("Adjacency list:\n");

    for (size_t vertex = 0; vertex < graph->vertex_count; vertex++) {
        printf("%zu -> ", vertex);
        for (ALNode* current = graph->heads[vertex];
             current != NULL;
             current = current->next) {
            printf("%zu -> ", current->neighbor);
        }
        printf("\n");
    }
}
void al_bfs(ALGraph* graph, size_t start)
{
    if (graph == NULL || start >= graph->vertex_count) {
        return;
    }
    size_t* queue = malloc(graph->vertex_count * sizeof(*queue));
    bool* visited = calloc(graph->vertex_count, sizeof(*visited));
    if (queue == NULL || visited == NULL) {
        free(queue);
        free(visited);
        return;
    }
    size_t front = 0;
    size_t rear = 0;

    queue[rear++] = start;
    visited[start] = true;
    printf("\nBFS Traversal\n");

    while (front < rear) {
        size_t vertex = queue[front++];
        printf("%zu -> ", vertex);

        ALNode* current = graph->heads[vertex];

        while (current != NULL) {
            size_t neighbor = current->neighbor;

            if (!visited[neighbor]) {
                visited[neighbor] = true;
                queue[rear++] = neighbor;
            }
            current = current->next;
        }
    }
    printf("\n");
    free(queue);
    free(visited);
}
static void al_dfs_visit(ALGraph* graph, size_t vertex, bool* visited)
{
    visited[vertex] = true;
    printf("%zu -> ", vertex);

    for (ALNode* current = graph->heads[vertex];
         current != NULL;
         current = current->next) {

        if (visited[current->neighbor] == false) {
            al_dfs_visit(graph, current->neighbor, visited);
        }
    }
}
void al_dfs(ALGraph* graph, size_t start)
{
    if (graph == NULL || start >= graph->vertex_count) {
        return;
    }
    bool* visited = calloc(graph->vertex_count, sizeof(*visited));
    if (visited == NULL) {
        return;
    }
    printf("\nDFS Traversal\n");
    al_dfs_visit(graph, start, visited);
    printf("\n");

    free(visited);
}
void al_destroy(ALGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    for (size_t i = 0; i < graph->vertex_count; i++) {
        ALNode* current = graph->heads[i];

        while (current != NULL) {
            ALNode* next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->heads);
    free(graph);
}