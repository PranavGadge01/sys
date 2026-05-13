#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 1000

void buildLPS(char *pat, int m, int lps[]) {
    lps[0] = 0;
    int len = 0, i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) { lps[i++] = ++len; }
        else if (len) len = lps[len - 1];
        else lps[i++] = 0;
    }
}

void kmp(char *text, char *pat) {
    int n = strlen(text), m = strlen(pat);
    int lps[m];
    buildLPS(pat, m, lps);

    int i = 0, j = 0, found = 0;
    while (i < n) {
        if (text[i] == pat[j]) { i++; j++; }
        if (j == m) {
            printf("Pattern found at index %d\n", i - j);
            found = 1;
            j = lps[j - 1];
        } else if (i < n && text[i] != pat[j]) {
            if (j) j = lps[j - 1];
            else i++;
        }
    }
    if (!found) printf("Pattern not found\n");
}

int main() {
    char text[MAX], pat[MAX];
    printf("Enter text: ");
    scanf("%s", text);
    printf("Enter pattern: ");
    scanf("%s", pat);

    clock_t start = clock();
    kmp(text, pat);
    clock_t end = clock();

    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
