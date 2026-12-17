#include "adjacency_list_graph.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ALNode {
    size_t vertex;
    struct ALNode* next;
} ALNode;

struct AdjacencyListGraph {
    struct ALNode** heads;
    size_t vertex_count;
    bool is_directed;
};

ALGraph* al_create(size_t vertices, bool is_directed)
{
    ALGraph* graph = malloc(sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }
    graph->heads = calloc(vertices, sizeof(ALNode*));
    if (graph->heads == NULL) {
        free(graph);
        return NULL;
    }
    graph->vertex_count = vertices;
    graph->is_directed = is_directed;

    return graph;
}
static ALNode* node_create(size_t vertex)
{
    ALNode* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->vertex = vertex;
    new_node->next = NULL;

    return new_node;
}
static bool has_directed_edge(ALNode* head, size_t vertex)
{
    for (ALNode* current = head; current != NULL; current = current->next) {
        if (current->vertex == vertex) {
            return true;
        }
    }
    return false;
}
bool al_add_edge(ALGraph* graph, size_t u, size_t v)
{
    if (graph == NULL || u >= graph->vertex_count || v >= graph->vertex_count) {
        return false;
    }
    if (has_directed_edge(graph->heads[u], v)) {
        return false;
    }
    ALNode* new_node = node_create(v);
    if (new_node == NULL) {
        return false;
    }
    ALNode* reverse_node = NULL;
    if (graph->is_directed == false && u != v) {
        reverse_node = node_create(u);

        if (reverse_node == NULL) {
            free(new_node);
            return false;
        }
    }
    new_node->next = graph->heads[u];
    graph->heads[u] = new_node;

    if (reverse_node != NULL) {
        reverse_node->next = graph->heads[v];
        graph->heads[v] = reverse_node;
    }
    return true;
}
static bool remove_directed_edge(ALNode** head, size_t vertex)
{
    if (head == NULL || *head == NULL) {
        return false;
    }
    ALNode* prev = NULL;
    ALNode* current = *head;

    while (current != NULL) {
        if (current->vertex == vertex) {
            break;
        }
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
bool al_remove_edge(ALGraph* graph, size_t u, size_t v)
{
    if (graph == NULL || u >= graph->vertex_count || v >= graph->vertex_count) {
        return false;
    }
    if (remove_directed_edge(&graph->heads[u], v) == false) {
        return false;
    }
    if (graph->is_directed == false && u != v) {
        remove_directed_edge(&graph->heads[v], u);
    }
    return true;
}
void al_print(ALGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    printf("Adjacency list:\n");

    for (size_t i = 0; i < graph->vertex_count; i++) {
        printf("%zu -> ", i);
        for (ALNode* current = graph->heads[i]; current; current = current->next) {
            printf("%zu -> ", current->vertex);
        }
        printf("\n");
    }
}
// void BFS(ALGraph* graph, size_t start)
//{
//     int* queue = malloc(graph->vertexCount * sizeof(int));
//     bool* visited = calloc(graph->vertexCount, sizeof(bool));
//
//     if (queue == NULL || visited == NULL) {
//         free(queue);
//         free(visited);
//         return;
//     }
//
//     int front = 0;
//     int rear = 0;
//
//     queue[rear++] = start;
//     visited[start] = true;
//
//     while (front < rear) {
//         int vertex = queue[front++];
//         printf("%d ", vertex);
//
//         Node* current = graph->adj[vertex];
//
//         while (current != NULL) {
//             int nextVertex = current->vertex;
//
//             if (!visited[nextVertex]) {
//                 visited[nextVertex] = true;
//                 queue[rear++] = nextVertex;
//             }
//
//             current = current->next;
//         }
//     }
//
//     free(queue);
//     free(visited);
// }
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