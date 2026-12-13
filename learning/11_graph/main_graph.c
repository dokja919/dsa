#include "adjacency_matrix_graph.h"
#include <stddef.h>

void am_test(void)
{
    size_t vertex_count = 4;
    AMGraph* graph = am_create(vertex_count);
    if (graph == NULL) {
        return;
    }
    am_add_edge(graph, 0, 1);
    am_add_edge(graph, 0, 2);
    am_add_edge(graph, 1, 2);
    am_add_edge(graph, 2, 3);

    am_print(graph);

    am_bfs(graph, 0);

    am_destroy(graph);
}
int main(void)
{
    size_t graph_number = 0;

    switch (graph_number) {
    case 0:
        am_test();
        break;
    case 1:
        // al_test();
        break;
    }
    return 0;
}