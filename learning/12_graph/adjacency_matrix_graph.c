#include "adjacency_matrix_graph.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct AdjacencyMatrixGraph {
    bool** matrix;
    size_t vertex_count;
    bool is_directed;
};

AMGraph* am_create(size_t vertex_count, bool is_directed)
{
    AMGraph* graph = malloc(sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }
    if (vertex_count == 0) {
        vertex_count = 1;
    }
    graph->matrix = malloc(vertex_count * sizeof(*graph->matrix));
    if (graph->matrix == NULL) {
        free(graph);
        return NULL;
    }
    for (size_t i = 0; i < vertex_count; i++) {
        graph->matrix[i] = calloc(vertex_count, sizeof(**graph->matrix));

        if (graph->matrix[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(graph->matrix[j]);
            }
            free(graph->matrix);
            free(graph);
            return NULL;
        }
    }
    graph->vertex_count = vertex_count;
    graph->is_directed = is_directed;

    return graph;
}
// void addVertex(GraphAdjMat* graph, int val)
//{
//    if (graph->size == MAX_SIZE) {
//        return;
//    }
//    int n = graph->size;
//    graph->vertices[n] = val;
//    for (int i = 0; i <= n; i++) {
//        graph->adjMat[n][i] = graph->adjMat[i][n] = 0;
//    }
//    graph->size++;
//}
// void removeVertex(GraphAdjMat* graph, int index)
//{
//     if (index < 0 || index >= graph->size) {
//         return;
//     }
//     for (int i = index; i < graph->size - 1; i++) {
//         graph->vertices[i] = graph->vertices[i + 1];
//     }
//     for (int i = index; i < graph->size - 1; i++) {
//         for (int j = 0; j < graph->size; j++) {
//             graph->adjMat[i][j] = graph->adjMat[i + 1][j];
//         }
//     }
//     for (int i = 0; i < graph->size; i++) {
//         for (int j = index; j < graph->size - 1; j++) {
//             graph->adjMat[i][j] = graph->adjMat[i][j + 1];
//         }
//     }
//     graph->size--;
// }
bool am_add_edge(AMGraph* graph, size_t vertex_1, size_t vertex_2)
{
    if (graph == NULL || vertex_1 >= graph->vertex_count || vertex_2 >= graph->vertex_count) {
        return false;
    }
    graph->matrix[vertex_1][vertex_2] = true;
    if (graph->is_directed == false) {
        graph->matrix[vertex_2][vertex_1] = true;
    }
    return true;
}
bool am_remove_edge(AMGraph* graph, size_t vertex_1, size_t vertex_2)
{
    if (graph == NULL || vertex_1 >= graph->vertex_count || vertex_2 >= graph->vertex_count) {
        return false;
    }
    graph->matrix[vertex_1][vertex_2] = false;

    if (graph->is_directed == false) {
        graph->matrix[vertex_2][vertex_1] = false;
    }
    return true;
}
void am_print(AMGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    printf("Adjacency Matrix:\n");

    for (size_t i = 0; i < graph->vertex_count; i++) {
        for (size_t j = 0; j < graph->vertex_count; j++) {
            printf("%d ", graph->matrix[i][j]);
        }
        printf("\n");
    }
}
void am_bfs(AMGraph* graph, size_t start)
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

        for (size_t neighbor = 0; neighbor < graph->vertex_count; neighbor++) {
            if (graph->matrix[vertex][neighbor] == true && visited[neighbor] == false) {
                visited[neighbor] = true;
                queue[rear++] = neighbor;
            }
        }
    }
    printf("\n");
    free(queue);
    free(visited);
}
static void am_dfs_visit(AMGraph* graph, size_t vertex, bool* visited)
{
    visited[vertex] = true;
    printf("%zu -> ", vertex);

    for (size_t neighbor = 0; neighbor < graph->vertex_count; neighbor++) {
        if (graph->matrix[vertex][neighbor] && visited[neighbor] == false) {
            am_dfs_visit(graph, neighbor, visited);
        }
    }
}
void am_dfs(AMGraph* graph, size_t start)
{
    if (graph == NULL || start >= graph->vertex_count) {
        return;
    }
    bool* visited = calloc(graph->vertex_count, sizeof(*visited));
    if (visited == NULL) {
        return;
    }
    printf("\nDFS Traversal\n");
    am_dfs_visit(graph, start, visited);
    printf("\n");

    free(visited);
}
void am_destroy(AMGraph* graph)
{
    if (graph == NULL) {
        return;
    }
    for (size_t i = 0; i < graph->vertex_count; i++) {
        free(graph->matrix[i]);
    }
    free(graph->matrix);
    free(graph);
}