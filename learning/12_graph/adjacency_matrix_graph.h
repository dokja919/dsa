#ifndef ADJACENCY_MATRIX_GRAPH_H
#define ADJACENCY_MATRIX_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

// typedef struct {
//     int key;
// } AMVertex;
typedef struct AdjacencyMatrixGraph AMGraph;

AMGraph* am_create(size_t vertex_count, bool is_directed);
void am_destroy(AMGraph* graph);
bool am_add_edge(AMGraph* graph, size_t u, size_t v);
bool am_remove_edge(AMGraph* graph, size_t u, size_t v);
void am_print(AMGraph* graph);
void am_bfs(AMGraph* graph, size_t start);
void am_dfs(AMGraph* graph, size_t start);

#endif