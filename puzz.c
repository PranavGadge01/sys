#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 4
#define MAXNODES 500000

typedef struct {
    int board[N * N];
    int g, h, f, zpos;
} Node;

Node heap[MAXNODES];
int heapSize = 0;

int goalBoard[N * N] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0};

int manhattan(int board[]) {
    int dist = 0;
    for (int i = 0; i < N * N; i++) {
        int v = board[i];
        if (v == 0) continue;
        int tr = (v - 1) / N, tc = (v - 1) % N;
        int cr = i / N, cc = i % N;
        dist += abs(cr - tr) + abs(cc - tc);
    }
    return dist;
}

void heapSwap(int a, int b) {
    Node t = heap[a]; heap[a] = heap[b]; heap[b] = t;
}

void pushNode(Node n) {
    heap[heapSize] = n;
    int i = heapSize++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].f > heap[i].f) { heapSwap(p, i); i = p; }
        else break;
    }
}

Node popNode() {
    Node top = heap[0];
    heap[0] = heap[--heapSize];
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, s = i;
        if (l < heapSize && heap[l].f < heap[s].f) s = l;
        if (r < heapSize && heap[r].f < heap[s].f) s = r;
        if (s == i) break;
        heapSwap(i, s); i = s;
    }
    return top;
}

int isGoal(int board[]) {
    return memcmp(board, goalBoard, N * N * sizeof(int)) == 0;
}

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

void solve(int start[]) {
    Node init;
    memcpy(init.board, start, N * N * sizeof(int));
    init.g = 0;
    init.h = manhattan(start);
    init.f = init.h;
    for (int i = 0; i < N * N; i++) if (start[i] == 0) init.zpos = i;
    pushNode(init);

    while (heapSize > 0) {
        Node cur = popNode();
        if (isGoal(cur.board)) {
            printf("Solved in %d moves\n", cur.g);
            return;
        }
        int zr = cur.zpos / N, zc = cur.zpos % N;
        for (int d = 0; d < 4; d++) {
            int nr = zr + dr[d], nc = zc + dc[d];
            if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            Node next = cur;
            int npos = nr * N + nc;
            next.board[cur.zpos] = next.board[npos];
            next.board[npos] = 0;
            next.zpos = npos;
            next.g = cur.g + 1;
            next.h = manhattan(next.board);
            next.f = next.g + next.h;
            if (heapSize < MAXNODES - 1) pushNode(next);
        }
    }
    printf("No solution found within node limit\n");
}

int main() {
    int board[N * N];
    printf("Enter 16 numbers row by row (0 for blank):\n");
    for (int i = 0; i < N * N; i++) scanf("%d", &board[i]);

    clock_t start = clock();
    solve(board);
    clock_t end = clock();

    printf("Time: %.6lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}
