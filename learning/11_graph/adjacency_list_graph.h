#ifndef ADJACENCY_LIST_GRAPH_H
#define ADJACENCY_LIST_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

// typedef struct {
//     int key;
// } ALVertex;
typedef struct AdjacencyListGraph ALGraph;

ALGraph* al_create(size_t size, bool is_directed);
void al_destroy(ALGraph* graph);
bool al_add_edge(ALGraph* graph, size_t u, size_t v);
bool al_remove_edge(ALGraph* graph, size_t u, size_t v);
void al_print(ALGraph* graph);
void al_bfs(ALGraph* graph, size_t start);

#endif // !ADJACENCY_LIST_GRAPH_H
