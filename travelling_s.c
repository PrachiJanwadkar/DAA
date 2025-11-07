#include <stdio.h>
#include <limits.h>

#define MAX 10

int n;                         // Number of cities
int cost[MAX][MAX];             // Cost matrix
int visited[MAX];               // Visited cities
int final_path[MAX];             // Store the best path
int best_cost = INT_MAX;         // Minimum cost found

// Function to copy temporary solution to final solution
void copyPath(int curr_path[]) {
    for (int i = 0; i <= n; i++)
        final_path[i] = curr_path[i];
}

// Function to find the minimum edge cost for a given city
int firstMin(int i) {
    int min = INT_MAX;
    for (int k = 0; k < n; k++)
        if (cost[i][k] != 0 && cost[i][k] < min)
            min = cost[i][k];
    return min;
}

// Function to find the second minimum edge cost for a given city
int secondMin(int i) {
    int first = INT_MAX, second = INT_MAX;
    for (int j = 0; j < n; j++) {
        if (i == j)
            continue;
        if (cost[i][j] <= first) {
            second = first;
            first = cost[i][j];
        } else if (cost[i][j] <= second && cost[i][j] != first)
            second = cost[i][j];
    }
    return second;
}

// Recursive function to solve TSP using Branch and Bound
void TSPRec(int curr_bound, int curr_weight, int level, int curr_path[]) {
    // Base case: if all cities are visited
    if (level == n) {
        // Check if there is an edge from last to first
        if (cost[curr_path[level - 1]][curr_path[0]] != 0) {
            int curr_res = curr_weight + cost[curr_path[level - 1]][curr_path[0]];
            if (curr_res < best_cost) {
                copyPath(curr_path);
                best_cost = curr_res;
            }
        }
        return;
    }

    // Try all cities as next candidates
    for (int i = 0; i < n; i++) {
        if (cost[curr_path[level - 1]][i] != 0 && visited[i] == 0) {
            int temp = curr_bound;
            curr_weight += cost[curr_path[level - 1]][i];

            // Bound calculation
            if (level == 1)
                curr_bound -= ((firstMin(curr_path[level - 1]) + firstMin(i)) / 2);
            else
                curr_bound -= ((secondMin(curr_path[level - 1]) + firstMin(i)) / 2);

            // If promising
            if (curr_bound + curr_weight < best_cost) {
                curr_path[level] = i;
                visited[i] = 1;

                TSPRec(curr_bound, curr_weight, level + 1, curr_path);
            }

            // Backtrack
            curr_weight -= cost[curr_path[level - 1]][i];
            curr_bound = temp;

            for (int j = 0; j < n; j++)
                visited[i] = 0;
            for (int j = 1; j < level; j++)
                visited[curr_path[j]] = 1;
        }
    }
}

// Function to solve TSP using Branch and Bound
void TSP() {
    int curr_path[MAX];
    int curr_bound = 0;

    // Compute initial lower bound
    for (int i = 0; i < n; i++)
        curr_bound += (firstMin(i) + secondMin(i));
    curr_bound = (curr_bound & 1) ? curr_bound / 2 + 1 : curr_bound / 2;

    // Initialize path and visited array
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[0] = 1;
    curr_path[0] = 0;

    TSPRec(curr_bound, 0, 1, curr_path);
}

int main() {
    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter cost matrix (use 0 for no path):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    TSP();

    printf("\nMinimum cost: %d\n", best_cost);
    printf("Path: ");
    for (int i = 0; i < n; i++)
        printf("%d -> ", final_path[i]);
    printf("%d\n", final_path[0]);

    return 0;
}
