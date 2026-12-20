#ifndef ADJACENCY_LIST_GRAPH_H
#define ADJACENCY_LIST_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

// typedef struct {
//     int key;
// } ALVertex;
typedef struct AdjacencyListGraph ALGraph;

ALGraph* al_create(size_t vertex_count, bool is_directed);
void al_destroy(ALGraph* graph);
bool al_add_edge(ALGraph* graph, size_t vertex_1, size_t vertex_2);
bool al_remove_edge(ALGraph* graph, size_t vertex_1, size_t vertex_2);
void al_print(ALGraph* graph);
void al_bfs(ALGraph* graph, size_t start);
void al_dfs(ALGraph* graph, size_t start);

#endif // !ADJACENCY_LIST_GRAPH_H
