#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 256

typedef struct Node {
    char ch;
    int freq;
    struct Node *left, *right;
} Node;

typedef struct {
    Node *data[MAX];
    int size;
} MinHeap;

Node *newNode(char ch, int freq) {
    Node *n = malloc(sizeof(Node));
    n->ch = ch; n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

void push(MinHeap *h, Node *n) {
    int i = h->size++;
    h->data[i] = n;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p]->freq > h->data[i]->freq) {
            Node *t = h->data[p]; h->data[p] = h->data[i]; h->data[i] = t;
            i = p;
        } else break;
    }
}

Node *pop(MinHeap *h) {
    Node *top = h->data[0];
    h->data[0] = h->data[--(h->size)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < h->size && h->data[l]->freq < h->data[s]->freq) s = l;
        if (r < h->size && h->data[r]->freq < h->data[s]->freq) s = r;
        if (s == i) break;
        Node *t = h->data[i]; h->data[i] = h->data[s]; h->data[s] = t;
        i = s;
    }
    return top;
}

void printCodes(Node *root, char *code, int depth) {
    if (!root->left && !root->right) {
        code[depth] = '\0';
        printf("'%c' : %s\n", root->ch, code);
        return;
    }
    if (root->left)  { code[depth] = '0'; printCodes(root->left,  code, depth + 1); }
    if (root->right) { code[depth] = '1'; printCodes(root->right, code, depth + 1); }
}

int main() {
    int n;
    printf("Enter number of characters: ");
    scanf("%d", &n);
    MinHeap h; h.size = 0;
    printf("Enter character and frequency for each:\n");
    for (int i = 0; i < n; i++) {
        char ch; int freq;
        scanf(" %c %d", &ch, &freq);
        push(&h, newNode(ch, freq));
    }

    clock_t start = clock();

    while (h.size > 1) {
        Node *l = pop(&h), *r = pop(&h);
        Node *merged = newNode('$', l->freq + r->freq);
        merged->left = l; merged->right = r;
        push(&h, merged);
    }
    Node *root = pop(&h);

    clock_t end = clock();

    char code[MAX];
    printf("Huffman Codes:\n");
    printCodes(root, code, 0);
    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
