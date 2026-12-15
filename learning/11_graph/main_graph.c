#include "adjacency_list_graph.h"
#include "adjacency_matrix_graph.h"
#include <stddef.h>

void am_test(void)
{
    size_t vertex_count = 4;
    bool is_directed = true;

    AMGraph* graph = am_create(vertex_count, is_directed);
    if (graph == NULL) {
        return;
    }
    am_add_edge(graph, 0, 1);

    size_t edges[][2] = {
        { 0, 2 },
        { 1, 2 },
        { 3, 2 }
    };
    size_t edge_count = sizeof(edges) / sizeof(edges[0]);

    for (size_t i = 0; i < edge_count; i++) {
        if (am_add_edge(graph, edges[i][0], edges[i][1]) == false) {
            break;
        }
    }
    am_print(graph);
    am_bfs(graph, 0);

    am_destroy(graph);
}
void al_test(void)
{
    size_t vertex_count = 5;
    bool is_directed = true;

    ALGraph* graph = al_create(vertex_count, is_directed);
    if (graph == NULL) {
        return;
    }
    al_add_edge(graph, 0, 1);

    size_t edges[][2] = {
        { 0, 4 },
        { 1, 2 },
        { 1, 3 },
        { 1, 4 },
        { 2, 3 },
        { 3, 4 }
    };
    size_t edge_count = sizeof(edges) / sizeof(edges[0]);

    for (size_t i = 0; i < edge_count; i++) {
        if (al_add_edge(graph, edges[i][0], edges[i][1]) == false) {
            break;
        }
    }
    al_print(graph);
    // al_bfs(graph, 0);

    al_destroy(graph);
}
int main(void)
{
    size_t graph_number = 1;

    switch (graph_number) {
    case 0:
        am_test();
        break;
    case 1:
        al_test();
        break;
    }
    return 0;
}