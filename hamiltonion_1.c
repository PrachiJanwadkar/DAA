#include <stdio.h>

#define V 10  // maximum number of vertices
int graph[V][V];
int path[V];

// Function to print the Hamiltonian Cycle
void printSolution(int n) {
    printf("\nHamiltonian Cycle Found: ");
    for (int i = 0; i < n; i++)
        printf("%d -> ", path[i]);
    printf("%d\n", path[0]); // back to start
}

// Check if current vertex can be added to the Hamiltonian Cycle
int isSafe(int v, int pos, int n) {
    // Check if this vertex is adjacent to the previous vertex
    if (graph[path[pos - 1]][v] == 0)
        return 0;

    // Check if vertex has already been included
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return 0;

    return 1;
}

// Recursive utility function to solve Hamiltonian Cycle problem
int hamCycleUtil(int pos, int n) {
    // Base case: if all vertices are included
    if (pos == n) {
        // Check if last vertex is connected to the first
        if (graph[path[pos - 1]][path[0]] == 1)
            return 1;
        else
            return 0;
    }

    // Try different vertices as the next candidate
    for (int v = 1; v < n; v++) {
        if (isSafe(v, pos, n)) {
            path[pos] = v;

            if (hamCycleUtil(pos + 1, n) == 1)
                return 1;

            // Backtrack
            path[pos] = -1;
        }
    }

    return 0;
}

// Solves the Hamiltonian Cycle problem using backtracking
int hamCycle(int n) {
    for (int i = 0; i < n; i++)
        path[i] = -1;

    // Start from vertex 0
    path[0] = 0;

    if (hamCycleUtil(1, n) == 0) {
        printf("\nNo Hamiltonian Cycle exists in the given graph.\n");
        return 0;
    }

    printSolution(n);
    return 1;
}

int main() {
    int n;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    hamCycle(n);
    return 0;
}
