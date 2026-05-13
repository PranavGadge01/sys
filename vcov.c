#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

int graph[MAX][MAX], inCover[MAX];
int n, e;

void vertexCover() {
    int visited[MAX][MAX] = {0};
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (graph[u][v] && !visited[u][v] && !inCover[u] && !inCover[v]) {
                inCover[u] = 1;
                inCover[v] = 1;
                for (int k = 0; k < n; k++) {
                    visited[u][k] = visited[k][u] = 1;
                    visited[v][k] = visited[k][v] = 1;
                }
            }
        }
    }
}

int main() {
    printf("Enter vertices and edges: ");
    scanf("%d %d", &n, &e);
    printf("Enter edges (u v) 0-indexed:\n");
    for (int i = 0; i < e; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = graph[v][u] = 1;
    }

    clock_t start = clock();
    vertexCover();
    clock_t end = clock();

    printf("Vertex Cover: { ");
    int size = 0;
    for (int i = 0; i < n; i++) {
        if (inCover[i]) { printf("%d ", i); size++; }
    }
    printf("}\nCover size: %d\n", size);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
