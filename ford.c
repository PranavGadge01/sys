#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define INF 1e9

int cap[MAX][MAX], n;
int parent[MAX], visited[MAX];

int bfs(int s, int t) {
    memset(visited, 0, sizeof(visited));
    visited[s] = 1;
    int queue[MAX], front = 0, rear = 0;
    queue[rear++] = s;
    while (front < rear) {
        int u = queue[front++];
        for (int v = 0; v < n; v++) {
            if (!visited[v] && cap[u][v] > 0) {
                visited[v] = 1;
                parent[v] = u;
                if (v == t) return 1;
                queue[rear++] = v;
            }
        }
    }
    return 0;
}

int fordfulkerson(int s, int t) {
    int maxflow = 0;
    while (bfs(s, t)) {
        int pathflow = 1e9;
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            if (cap[u][v] < pathflow) pathflow = cap[u][v];
        }
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            cap[u][v] -= pathflow;
            cap[v][u] += pathflow;
        }
        maxflow += pathflow;
    }
    return maxflow;
}

int main() {
    int e, s, t;
    printf("Enter vertices and edges: ");
    scanf("%d %d", &n, &e);
    memset(cap, 0, sizeof(cap));
    printf("Enter each edge (u v capacity):\n");
    for (int i = 0; i < e; i++) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);
        cap[u][v] += c;
    }
    printf("Enter source and sink: ");
    scanf("%d %d", &s, &t);

    clock_t start = clock();
    int result = fordfulkerson(s, t);
    clock_t end = clock();

    printf("Maximum Flow: %d\n", result);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
