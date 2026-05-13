#include <stdio.h>
#include <time.h>

#define MAX 100

typedef struct {
    int w, v;
    double ratio;
} Item;

void sort(Item a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j].ratio < a[j + 1].ratio) {
                Item t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
}

int main() {
    int n, W;
    printf("Enter number of items and capacity: ");
    scanf("%d %d", &n, &W);
    Item items[n];
    printf("Enter weight and value for each item:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &items[i].w, &items[i].v);
        items[i].ratio = (double)items[i].v / items[i].w;
    }

    clock_t start = clock();

    sort(items, n);
    double total = 0;
    int rem = W;
    for (int i = 0; i < n && rem > 0; i++) {
        if (items[i].w <= rem) {
            total += items[i].v;
            rem -= items[i].w;
        } else {
            total += items[i].ratio * rem;
            rem = 0;
        }
    }

    clock_t end = clock();

    printf("Maximum value: %.2lf\n", total);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
