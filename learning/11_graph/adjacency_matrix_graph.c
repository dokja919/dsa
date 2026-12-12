#include <stdbool.h>
#include <stdio.h>

#define size 4

void add_edge(bool mat[][size], size_t u, size_t v)
{
    mat[u][v] = 1;
    mat[v][u] = 1;
}

void breadth_first_search(bool mat[][size], size_t n, size_t start)
{
    size_t queue[size];
    size_t front = 0;
    size_t rear = 0;

    bool visited[size] = { 0 };

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        size_t current = queue[front++];

        printf("%zu ", current);

        for (size_t i = 0; i < n; i++) {
            if (mat[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}
void print(bool mat[][size], size_t n)
{
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++)
            printf("%d ", mat[i][j]);
        printf("\n");
    }
}
int main()
{
    bool graph[size][size] = { 0 };

    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 2, 3);

    printf("Adjacency Matrix Representation\n");
    print(graph, size);

    printf("\nBFS Traversal\n");
    breadth_first_search(graph, size, 0);

    return 0;
}