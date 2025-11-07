#include <stdio.h>
#include <limits.h>

#define V 10  // Maximum number of vertices

int minKey(int key[], int mstSet[], int n) {
    int min = INT_MAX, min_index;
    for (int v = 0; v < n; v++)
        if (mstSet[v] == 0 && key[v] < min)
            min = key[v], min_index = v;
    return min_index;
}

void printMST(int parent[], int graph[V][V], int n) {
    int totalCost = 0;
    printf("\nRoads constructed between neighborhoods:\n");
    printf("Edge\tDistance\n");
    for (int i = 1; i < n; i++) {
        printf("%d - %d\t%d\n", parent[i], i, graph[i][parent[i]]);
        totalCost += graph[i][parent[i]];
    }
    printf("\nMinimum total length of roads: %d\n", totalCost);
}

void primMST(int graph[V][V], int n) {
    int parent[V]; // To store constructed MST
    int key[V];    // Key values to pick minimum weight edge
    int mstSet[V]; // To represent set of vertices included in MST

    // Initialize all keys as INFINITE
    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        mstSet[i] = 0;
    }

    // Start from the first vertex
    key[0] = 0;
    parent[0] = -1;

    // The MST will have n-1 edges
    for (int count = 0; count < n - 1; count++) {
        int u = minKey(key, mstSet, n);
        mstSet[u] = 1;

        // Update key value and parent for adjacent vertices
        for (int v = 0; v < n; v++)
            if (graph[u][v] && mstSet[v] == 0 && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
    }

    printMST(parent, graph, n);
}

int main() {
    int n;
    printf("Enter number of neighborhoods (max %d): ", V);
    scanf("%d", &n);

    int graph[V][V];
    printf("Enter the distance matrix (use 0 if no direct road):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    primMST(graph, n);
    return 0;
}
