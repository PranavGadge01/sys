#include <stdio.h>
#include <time.h>
#include <limits.h>

#define MAX 100

int graph[MAX][MAX], dist[MAX], visited[MAX];

int minDist(int n) {
    int min = INT_MAX, idx = -1;
    for (int i = 0; i < n; i++)
        if (!visited[i] && dist[i] < min) { min = dist[i]; idx = i; }
    return idx;
}

void dijkstra(int n, int src) {
    for (int i = 0; i < n; i++) { dist[i] = INT_MAX; visited[i] = 0; }
    dist[src] = 0;
    for (int count = 0; count < n - 1; count++) {
        int u = minDist(n);
        if (u == -1) break;
        visited[u] = 1;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }
}

int main() {
    int n, src;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);
    printf("Enter source vertex (0-indexed): ");
    scanf("%d", &src);

    clock_t start = clock();
    dijkstra(n, src);
    clock_t end = clock();

    printf("Vertex\tDistance from %d\n", src);
    for (int i = 0; i < n; i++) {
        if (dist[i] == INT_MAX) printf("%d\tINF\n", i);
        else printf("%d\t%d\n", i, dist[i]);
    }
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
