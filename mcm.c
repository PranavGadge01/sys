#include <stdio.h>
#include <time.h>
#include <limits.h>

#define MAX 20

int dp[MAX][MAX], split[MAX][MAX];

void mcm(int p[], int n) {
    for (int i = 1; i < n; i++) dp[i][i] = 0;

    for (int len = 2; len < n; len++) {
        for (int i = 1; i < n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }
}

void printOrder(int i, int j) {
    if (i == j) {
        printf("M%d", i);
        return;
    }
    printf("(");
    printOrder(i, split[i][j]);
    printOrder(split[i][j] + 1, j);
    printf(")");
}

int main() {
    int n;
    printf("Enter number of matrices: ");
    scanf("%d", &n);
    int p[n + 1];
    printf("Enter dimensions (p[0] to p[n]): ");
    for (int i = 0; i <= n; i++) scanf("%d", &p[i]);

    clock_t start = clock();
    mcm(p, n + 1);
    clock_t end = clock();

    printf("Minimum multiplications: %d\n", dp[1][n]);
    printf("Optimal order: ");
    printOrder(1, n);
    printf("\nTime: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
