#include <stdio.h>
#define MAX_NODES 1000
#define INF 1000000000
int n; // number of nodes
int e; // number of edges
int capacity[MAX_NODES][MAX_NODES];
int flow[MAX_NODES][MAX_NODES];
int color[MAX_NODES];
int pred[MAX_NODES];
#define WHITE 0
#define GRAY 1
#define BLACK 2
int q[MAX_NODES + 2];
int head, tail;
void enqueue(int x) {
    q[tail++] = x;
    color[x] = GRAY;
}
int dequeue() {
    int x = q[head++];
    color[x] = BLACK;
    return x;
}
int min(int a, int b) {
    return a < b ? a : b;
}
int bfs(int start, int target) {
    for (int i = 0; i < n; i++) color[i] = WHITE;
    head = tail = 0;
    enqueue(start);
    pred[start] = -1;
    while (head != tail) {
        int u = dequeue();
        for (int v = 0; v < n; v++) {
            if (color[v] == WHITE && capacity[u][v] - flow[u][v] > 0) {
                enqueue(v);
                pred[v] = u;
            }
        }
    }
    return color[target] == BLACK;
}
int fordFulkerson(int source, int sink) {
    int max_flow = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            flow[i][j] = 0;
    while (bfs(source, sink)) {
        int increment = INF;
        for (int u = sink; pred[u] >= 0; u = pred[u])
            increment = min(increment, capacity[pred[u]][u] - flow[pred[u]][u]);
        for (int u = sink; pred[u] >= 0; u = pred[u]) {
            flow[pred[u]][u] += increment;
            flow[u][pred[u]] -= increment;
        }
        max_flow += increment;
    }
    return max_flow;
}
int main() {
    n = 6;
    e = 8;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            capacity[i][j] = 0;
    capacity[0][1] = 8;
    capacity[0][4] = 3;
    capacity[1][2] = 9;
    capacity[2][4] = 7;
    capacity[2][5] = 2;
    capacity[3][5] = 5;
    capacity[4][2] = 7;
    capacity[4][3] = 4;
    int s = 0, t = 5;
    printf("Max Flow: %d\n", fordFulkerson(s, t));
    return 0;
}
