#include <stdio.h>
#include <time.h>

int n, board[20], count = 0;

int isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        if (board[i] == col || board[i] - col == i - row || board[i] - col == row - i)
            return 0;
    }
    return 1;
}

void solve(int row) {
    if (row == n) {
        count++;
        printf("Solution %d: ", count);
        for (int i = 0; i < n; i++) printf("(%d,%d) ", i, board[i]);
        printf("\n");
        return;
    }
    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solve(row + 1);
        }
    }
}

int main() {
    printf("Enter N (8 for 8-queens): ");
    scanf("%d", &n);

    clock_t start = clock();
    solve(0);
    clock_t end = clock();

    printf("Total solutions: %d\n", count);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
