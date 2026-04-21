#include <stdio.h>
#include <stdlib.h>

// Comparator function for qsort: compares edge weights
int comparator(const void *a, const void *b) {
    const int *edge1 = (const int *)a;
    const int *edge2 = (const int *)b;
    return edge1[2] - edge2[2];
}

// Initialize parent and rank arrays for union-find structure
void makeSet(int parent[], int rank[], int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;  // Each node is its own parent initially
        rank[i] = 0;    // Initial rank is zero
    }
}

// Find the representative (parent) of a set with path compression
int findParent(int parent[], int node) {
    if (parent[node] != node)
        parent[node] = findParent(parent, parent[node]);
    return parent[node];
}

// Union two sets by rank
void unionSet(int u, int v, int parent[], int rank[]) {
    u = findParent(parent, u);
    v = findParent(parent, v);

    if (u != v) {
        if (rank[u] < rank[v]) {
            parent[u] = v;
        } else if (rank[u] > rank[v]) {
            parent[v] = u;
        } else {
            parent[v] = u;
            rank[u]++;
        }
    }
}

// Kruskal’s algorithm to find Minimum Spanning Tree (MST) cost
int kruskalAlgo(int n, int edges[][3], int edgeCount) {
    // Sort edges by their weights in ascending order
    qsort(edges, edgeCount, sizeof(edges[0]), comparator);

    int parent[n], rank[n];
    makeSet(parent, rank, n);

    int minCost = 0;

    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int weight = edges[i][2];

        // Include edge if it doesn't cause a cycle
        if (findParent(parent, u) != findParent(parent, v)) {
            unionSet(u, v, parent, rank);
            minCost += weight;
        }
    }

    return minCost;
}

int main() {
    // Graph with 4 vertices (0 to 3) and 5 edges
    int vertices = 4;
    int edges[5][3] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };
    int edgeCount = 5;

    int result = kruskalAlgo(vertices, edges, edgeCount);

    printf("Minimum Spanning Tree cost: %d\n", result);

    return 0;
}
