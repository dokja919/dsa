#include <stdio.h>

void BFS(int vtx, int A[][8], int n)
{
    int Q[8]; // 큐
    int front = 0;
    int rear = 0;

    int visited[8] = { 0 };

    // Initial
    printf("%d, ", vtx); // Visit vertex
    visited[vtx] = 1;
    Q[rear++] = vtx;

    // Explore
    while (front < rear) {
        int u = Q[front++]; // Vertex u for exploring

        for (int v = 1; v < n; v++) {
            // Adjacent vertex and not visited
            if (A[u][v] == 1 && visited[v] == 0) {
                printf("%d, ", v); // Visit vertex
                visited[v] = 1;
                Q[rear++] = v;
            }
        }
    }

    printf("\n");
}

int main(void)
{

    int A[8][8] = {
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 1, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 0, 0, 0 },
        { 0, 1, 1, 0, 1, 1, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 1, 1, 0, 1, 1 },
        { 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 1, 0, 0 }
    };

    printf("Vertex: 1 -> ");
    BFS(1, A, 8);

    printf("Vertex: 4 -> ");
    BFS(4, A, 8);

    return 0;
}