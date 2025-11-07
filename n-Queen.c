#include <stdio.h>

#define MAX 20

int board[MAX];

// Function to print the solution
void printSolution(int n) {
    static int solutionCount = 1;
    printf("\nSolution #%d:\n", solutionCount++);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i] == j)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

// Function to check if placing a queen is safe
int isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        // Check column and diagonals
        if (board[i] == col || (i - board[i]) == (row - col) || (i + board[i]) == (row + col))
            return 0;
    }
    return 1;
}

// Recursive function to solve the N Queen problem
void solveNQueens(int row, int n) {
    if (row == n) {
        printSolution(n);
        return;
    }

    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solveNQueens(row + 1, n); // Recursive call
        }
    }
}

int main() {
    int n;
    printf("Enter the number of Queens: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Please enter N between 1 and %d\n", MAX);
        return 0;
    }

    solveNQueens(0, n);

    return 0;
}
