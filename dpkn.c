#include <stdio.h>
#include <time.h>

#define MAX 100

int dp[MAX][MAX];

int max(int a, int b) { return a > b ? a : b; }

int main() {
    int n, W;
    printf("Enter number of items and capacity: ");
    scanf("%d %d", &n, &W);
    int w[n], v[n];
    printf("Enter weights: ");
    for (int i = 0; i < n; i++) scanf("%d", &w[i]);
    printf("Enter values: ");
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);

    clock_t start = clock();

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= W; j++) {
            if (i == 0 || j == 0)
                dp[i][j] = 0;
            else if (w[i - 1] <= j)
                dp[i][j] = max(v[i - 1] + dp[i - 1][j - w[i - 1]], dp[i - 1][j]);
            else
                dp[i][j] = dp[i - 1][j];
        }
    }

    clock_t end = clock();

    printf("Maximum value: %d\n", dp[n][W]);

    printf("Items selected: ");
    int i = n, j = W;
    while (i > 0 && j > 0) {
        if (dp[i][j] != dp[i - 1][j]) {
            printf("Item%d(w=%d,v=%d) ", i, w[i - 1], v[i - 1]);
            j -= w[i - 1];
        }
        i--;
    }
    printf("\nTime: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
