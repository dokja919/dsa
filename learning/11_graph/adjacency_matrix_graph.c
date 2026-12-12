#include <stdbool.h>
#include <stdio.h>

#define size 4

void add_edge(bool mat[][size], size_t u, size_t v)
{
    mat[u][v] = true;
    mat[v][u] = true;
}
void breadth_first_search(bool matrix[][size], size_t n, size_t start)
{
    size_t queue[size];
    size_t front = 0;
    size_t rear = 0;

    bool visited[size] = { 0 };

    visited[start] = true;
    queue[rear++] = start;
    printf("\nBFS Traversal\n");

    while (front < rear) {
        size_t current = queue[front++];
        printf("%zu ", current);

        for (size_t i = 0; i < n; i++) {
            if (matrix[current][i] == true && visited[i] == false) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}
void print(bool mat[][size], size_t n)
{
    printf("Adjacency Matrix Representation\n");

    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            printf("%d ", mat[i][j]);
        }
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

    print(graph, size);

    breadth_first_search(graph, size, 0);

    return 0;
}