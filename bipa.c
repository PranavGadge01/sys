#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

int graph[MAX][MAX], matchL[MAX], matchR[MAX], visited[MAX];
int n, m;

int dfs(int u) {
    for (int v = 0; v < m; v++) {
        if (graph[u][v] && !visited[v]) {
            visited[v] = 1;
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchL[u] = v;
                matchR[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int bipartiteMatch() {
    memset(matchL, -1, sizeof(matchL));
    memset(matchR, -1, sizeof(matchR));
    int result = 0;
    for (int u = 0; u < n; u++) {
        memset(visited, 0, sizeof(visited));
        if (dfs(u)) result++;
    }
    return result;
}

int main() {
    printf("Enter left vertices, right vertices, edges: ");
    scanf("%d %d", &n, &m);
    int e;
    scanf("%d", &e);
    memset(graph, 0, sizeof(graph));
    printf("Enter edges (u v) 0-indexed:\n");
    for (int i = 0; i < e; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
    }

    clock_t start = clock();
    int result = bipartiteMatch();
    clock_t end = clock();

    printf("Maximum Bipartite Matching: %d\n", result);
    printf("Pairs:\n");
    for (int u = 0; u < n; u++)
        if (matchL[u] != -1)
            printf("L%d - R%d\n", u, matchL[u]);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
