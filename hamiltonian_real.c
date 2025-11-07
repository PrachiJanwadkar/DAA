#include <stdio.h>

#define V 10
int graph[V][V];
int path[V];

// Function to print the Hamiltonian Circuit
void printSolution(int n) {
    printf("\nHamiltonian Circuit Found:\n");
    for (int i = 0; i < n; i++)
        printf("%d -> ", path[i]);
    printf("%d\n", path[0]); // returning to start city
}

// Function to check if current vertex can be added
int isSafe(int v, int pos, int n) {
    if (graph[path[pos - 1]][v] == 0)
        return 0; // not connected
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return 0; // already included
    return 1;
}

// Recursive utility function to find Hamiltonian Circuit
int hamCycleUtil(int pos, int n) {
    if (pos == n) {
        // check if last city connects to the first
        if (graph[path[pos - 1]][path[0]] == 1)
            return 1;
        else
            return 0;
    }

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

// Function to solve Hamiltonian Circuit problem
void hamCycle(int n) {
    for (int i = 0; i < n; i++)
        path[i] = -1;

    path[0] = 0; // start from city 0

    if (hamCycleUtil(1, n) == 0)
        printf("\nNo Hamiltonian Circuit exists.\n");
    else
        printSolution(n);
}

int main() {
    int n;
    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    hamCycle(n);
    return 0;
}
