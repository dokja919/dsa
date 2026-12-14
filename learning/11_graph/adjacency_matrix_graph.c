#include "adjacency_matrix_graph.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct AdjacencyMatrixGraph {
    bool** matrix;
    size_t vertices;
    bool is_directed;
};

AMGraph* am_create(size_t vertices, bool is_directed)
{
    if (vertices == 0) {
        return NULL;
    }
    AMGraph* graph = malloc(sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }
    graph->vertices = vertices;
    graph->is_directed = is_directed;

    graph->matrix = malloc(vertices * sizeof(*graph->matrix));
    if (graph->matrix == NULL) {
        free(graph);
        return NULL;
    }
    for (size_t i = 0; i < vertices; i++) {
        graph->matrix[i] = calloc(vertices, sizeof(**graph->matrix));

        if (graph->matrix[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(graph->matrix[j]);
            }
            free(graph->matrix);
            free(graph);
            return NULL;
        }
    }
    return graph;
}
bool am_add_edge(AMGraph* graph, size_t u, size_t v)
{
    if (graph == NULL || u >= graph->vertices || v >= graph->vertices) {
        return false;
    }
    graph->matrix[u][v] = true;
    if (graph->is_directed == false) {
        graph->matrix[v][u] = true;
    }
    return true;
}
void am_print(AMGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    printf("Adjacency Matrix:\n");

    for (size_t i = 0; i < graph->vertices; i++) {
        for (size_t j = 0; j < graph->vertices; j++) {
            printf("%d ", graph->matrix[i][j]);
        }
        printf("\n");
    }
}
void am_bfs(AMGraph* graph, size_t start)
{
    if (graph == NULL || start >= graph->vertices) {
        return;
    }
    size_t* queue = malloc(graph->vertices * sizeof(*queue));
    bool* visited = calloc(graph->vertices, sizeof(*visited));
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
        size_t current = queue[front++];
        printf("%zu -> ", current);

        for (size_t i = 0; i < graph->vertices; i++) {
            if (graph->matrix[current][i] == true && visited[i] == false) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
    free(queue);
    free(visited);
}
void am_destroy(AMGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    for (size_t i = 0; i < graph->vertices; i++) {
        free(graph->matrix[i]);
    }
    free(graph->matrix);
    free(graph);
}