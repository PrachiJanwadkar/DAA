#include <stdio.h>

// Function to add two matrices
void addMatrix(int A[2][2], int B[2][2], int C[2][2]) {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            C[i][j] = A[i][j] + B[i][j];
}

// Function to subtract two matrices
void subMatrix(int A[2][2], int B[2][2], int C[2][2]) {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// Strassen’s Matrix Multiplication for 2x2 matrices
void strassenMultiply(int A[2][2], int B[2][2], int C[2][2]) {
    int M1, M2, M3, M4, M5, M6, M7;
    int A_result[2][2], B_result[2][2];

    // M1 = (A11 + A22) * (B11 + B22)
    M1 = (A[0][0] + A[1][1]) * (B[0][0] + B[1][1]);

    // M2 = (A21 + A22) * B11
    M2 = (A[1][0] + A[1][1]) * B[0][0];

    // M3 = A11 * (B12 - B22)
    M3 = A[0][0] * (B[0][1] - B[1][1]);

    // M4 = A22 * (B21 - B11)
    M4 = A[1][1] * (B[1][0] - B[0][0]);

    // M5 = (A11 + A12) * B22
    M5 = (A[0][0] + A[0][1]) * B[1][1];

    // M6 = (A21 - A11) * (B11 + B12)
    M6 = (A[1][0] - A[0][0]) * (B[0][0] + B[0][1]);

    // M7 = (A12 - A22) * (B21 + B22)
    M7 = (A[0][1] - A[1][1]) * (B[1][0] + B[1][1]);

    // Calculate C11, C12, C21, C22
    C[0][0] = M1 + M4 - M5 + M7;
    C[0][1] = M3 + M5;
    C[1][0] = M2 + M4;
    C[1][1] = M1 - M2 + M3 + M6;
}

int main() {
    int A[2][2], B[2][2], C[2][2];

    printf("Enter elements of Matrix A (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%d", &A[i][j]);

    printf("Enter elements of Matrix B (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%d", &B[i][j]);

    // Perform Strassen’s multiplication
    strassenMultiply(A, B, C);

    printf("\nResultant Matrix (C = A x B):\n");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++)
            printf("%d ", C[i][j]);
        printf("\n");
    }

    return 0;
}
