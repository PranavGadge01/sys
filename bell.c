#include <stdio.h>
#include <time.h>
#include <limits.h>

#define MAX 100

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX * MAX];
int dist[MAX];

int main() {
    int n, e, src;
    printf("Enter vertices, edges, source: ");
    scanf("%d %d %d", &n, &e, &src);
    printf("Enter each edge (u v weight):\n");
    for (int i = 0; i < e; i++)
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);

    clock_t start = clock();

    for (int i = 0; i < n; i++) dist[i] = INT_MAX;
    dist[src] = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < e; j++) {
            int u = edges[j].u, v = edges[j].v, w = edges[j].w;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }

    int negCycle = 0;
    for (int j = 0; j < e; j++) {
        int u = edges[j].u, v = edges[j].v, w = edges[j].w;
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) { negCycle = 1; break; }
    }

    clock_t end = clock();

    if (negCycle) {
        printf("Negative weight cycle detected\n");
    } else {
        printf("Vertex\tDistance from %d\n", src);
        for (int i = 0; i < n; i++) {
            if (dist[i] == INT_MAX) printf("%d\tINF\n", i);
            else printf("%d\t%d\n", i, dist[i]);
        }
    }
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
