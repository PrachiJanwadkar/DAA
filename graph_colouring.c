#include <stdio.h>

#define V 6  // Number of tasks

int graph[V][V] = {
    // Example adjacency matrix for task conflicts
    // 1 = conflict (cannot be on same machine)
    {0, 1, 1, 0, 0, 0},
    {1, 0, 1, 1, 0, 0},
    {1, 1, 0, 0, 1, 0},
    {0, 1, 0, 0, 1, 1},
    {0, 0, 1, 1, 0, 1},
    {0, 0, 0, 1, 1, 0}
};

int color[V]; // color[i] = assigned resource for task i

// Check if it's safe to assign a color (resource) to a task
int isSafe(int v, int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] && color[i] == c)
            return 0;  // Adjacent task has the same resource
    return 1;
}

// Backtracking function to assign colors (resources)
int graphColoringUtil(int m, int v) {
    if (v == V)
        return 1; // All tasks colored (assigned)

    for (int c = 1; c <= m; c++) {
        if (isSafe(v, c)) {
            color[v] = c; // assign this resource
            if (graphColoringUtil(m, v + 1))
                return 1;
            color[v] = 0; // backtrack
        }
    }
    return 0;
}

// Main function to start coloring
void graphColoring(int m) {
    for (int i = 0; i < V; i++)
        color[i] = 0;

    if (!graphColoringUtil(m, 0))
        printf("No valid resource allocation possible.\n");
    else {
        printf("\nTask -> Resource allocation:\n");
        for (int i = 0; i < V; i++)
            printf("Task %d -> Machine %d\n", i + 1, color[i]);
    }
}

int main() {
    int m = 4; // Number of resources
    printf("Resource Allocation using Graph Coloring\n");
    printf("Number of Tasks: %d\nNumber of Machines: %d\n", V, m);

    graphColoring(m);
    return 0;
}
