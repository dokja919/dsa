#include "adjacency_list_graph.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct ALNode {
    size_t vertex;
    struct ALNode* next;
} ALNode;

struct AdjacencyListGraph {
    size_t vertices;
    struct ALNode** list;
    bool is_directed;
};

ALGraph* al_create(size_t vertices, bool is_directed)
{
    ALGraph* graph = malloc(sizeof(*graph));
    graph->list = calloc(vertices, sizeof(ALNode*));
    if (graph == NULL || graph->list == NULL) {
        return NULL;
    }
    graph->vertices = vertices;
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
bool al_add_edge(ALGraph* graph, size_t u, size_t v)
{
    if (graph == NULL || u >= graph->vertices || v >= graph->vertices) {
        return false;
    }
    ALNode* new_node = node_create(v);
    if (new_node == NULL) {
        return false;
    }
    new_node->next = graph->list[u];
    graph->list[u] = new_node;

    if (graph->is_directed == true) {
        new_node = node_create(u);
        if (new_node == NULL) {
            return false;
        }
        new_node->next = graph->list[v];
        graph->list[v] = new_node;
    }
    return true;
}
void al_print(ALGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    printf("Adjacency list:\n");

    for (size_t i = 0; i < graph->vertices; i++) {
        printf("%zu -> ", i);
        for (ALNode* current = graph->list[i]; current; current = current->next) {
            printf("%zu -> ", current->vertex);
        }
        printf("\n");
    }
}
// void BFS(Graph* graph, int start)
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
    for (size_t i = 0; i < graph->vertices; i++) {
        ALNode* current = graph->list[i];

        while (current != NULL) {
            ALNode* next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->list);
    free(graph);
}