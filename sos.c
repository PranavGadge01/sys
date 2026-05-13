#include <stdio.h>
#include <time.h>

int a[100], n, target;

void subsets(int idx, int curr, int subset[], int size) {
    if (curr == target) {
        printf("{ ");
        for (int i = 0; i < size; i++) printf("%d ", subset[i]);
        printf("}\n");
        return;
    }
    for (int i = idx; i < n; i++) {
        if (curr + a[i] <= target) {
            subset[size] = a[i];
            subsets(i + 1, curr + a[i], subset, size + 1);
        }
    }
}

int main() {
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter elements: ");
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    printf("Enter target sum: ");
    scanf("%d", &target);

    clock_t start = clock();

    int subset[100];
    printf("Subsets with sum %d:\n", target);
    subsets(0, 0, subset, 0);

    clock_t end = clock();

    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
