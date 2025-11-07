#include <stdio.h>

#define MAX 20

int board[MAX];
int n;

// Function to print the allocation (similar to printing the N-Queens board)
void printSolution() {
    printf("\nResource Allocation (Conflict-Free):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i] == j)
                printf(" Q ");  // Q represents a task allocated to a processor
            else
                printf(" - ");
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if placing a task (queen) is conflict-free
int isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        if (board[i] == col || (board[i] - i) == (col - row) || (board[i] + i) == (col + row))
            return 0; // Conflict found
    }
    return 1;
}

// Backtracking function to allocate tasks (place queens)
void solve(int row) {
    if (row == n) {
        printSolution();
        return;
    }

    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solve(row + 1); // Allocate next task
        }
    }
}

int main() {
    printf("Enter number of tasks/resources (N): ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of tasks!\n");
        return 0;
    }

    printf("\nFinding conflict-free resource allocations...\n");
    solve(0);
    return 0;
}
