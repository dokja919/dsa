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
    graph->matrix = malloc(vertices * sizeof(*graph->matrix));
    if (graph == NULL || graph->matrix == NULL) {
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
    graph->vertices = vertices;
    graph->is_directed = is_directed;

    return graph;
}
// void addVertex(char label)
//{
//     struct Vertex* vertex =
//         (struct Vertex*)malloc(sizeof(struct Vertex));
//     vertex->label = label;
//     vertex->visited = false;
//     lstVertices[vertexCount++] = vertex;
// }
// void addVertex(GraphAdjMat* graph, int val)
//{
//    if (graph->size == MAX_SIZE) {
//        fprintf(stderr, "그래프의 정점 수가 최댓값에 도달함\n");
//        return;
//    }
//    // n번째 정점을 추가하고 n번째 행과 열을 0으로 초기화
//    int n = graph->size;
//    graph->vertices[n] = val;
//    for (int i = 0; i <= n; i++) {
//        graph->adjMat[n][i] = graph->adjMat[i][n] = 0;
//    }
//    graph->size++;
//}
//
///* 정점 삭제 */
// void removeVertex(GraphAdjMat* graph, int index)
//{
//     if (index < 0 || index >= graph->size) {
//         fprintf(stderr, "정점 인덱스가 범위를 벗어남\n");
//         return;
//     }
//     // 정점 리스트에서 인덱스가 index인 정점 삭제
//     for (int i = index; i < graph->size - 1; i++) {
//         graph->vertices[i] = graph->vertices[i + 1];
//     }
//     // 인접 행렬에서 인덱스가 index인 행 삭제
//     for (int i = index; i < graph->size - 1; i++) {
//         for (int j = 0; j < graph->size; j++) {
//             graph->adjMat[i][j] = graph->adjMat[i + 1][j];
//         }
//     }
//     // 인접 행렬에서 인덱스가 index인 열 삭제
//     for (int i = 0; i < graph->size; i++) {
//         for (int j = index; j < graph->size - 1; j++) {
//             graph->adjMat[i][j] = graph->adjMat[i][j + 1];
//         }
//     }
//     graph->size--;
// }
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
bool am_remove_edge(AMGraph* graph, size_t u, size_t v)
{
    if (graph == NULL || u >= graph->vertices || v >= graph->vertices) {
        return false;
    }
    graph->matrix[u][v] = 0;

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