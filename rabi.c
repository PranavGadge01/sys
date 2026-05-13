#include <stdio.h>
#include <string.h>
#include <time.h>

#define BASE 256
#define MOD  101

void rabinkarp(char *text, char *pat) {
    int n = strlen(text), m = strlen(pat);
    int ph = 0, th = 0, h = 1;

    for (int i = 0; i < m - 1; i++) h = (h * BASE) % MOD;

    for (int i = 0; i < m; i++) {
        ph = (BASE * ph + pat[i])  % MOD;
        th = (BASE * th + text[i]) % MOD;
    }

    int found = 0;
    for (int i = 0; i <= n - m; i++) {
        if (ph == th) {
            int match = 1;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pat[j]) { match = 0; break; }
            }
            if (match) { printf("Pattern found at index %d\n", i); found = 1; }
        }
        if (i < n - m) {
            th = (BASE * (th - text[i] * h) + text[i + m]) % MOD;
            if (th < 0) th += MOD;
        }
    }
    if (!found) printf("Pattern not found\n");
}

int main() {
    char text[1000], pat[100];
    printf("Enter text: ");
    scanf("%s", text);
    printf("Enter pattern: ");
    scanf("%s", pat);

    clock_t start = clock();
    rabinkarp(text, pat);
    clock_t end = clock();

    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
