// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// // Function to generate random matrix
// void generateMatrix(int n, int mat[n][n]) {
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < n; j++) {
//             mat[i][j] = rand() % 100;
//         }
//     }
// }

// // Function to multiply two matrices
// void multiplyMatrices(int n, int A[n][n], int B[n][n], int C[n][n]) {
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < n; j++) {
//             C[i][j] = 0;
//             for (int k = 0; k < n; k++) {
//                 C[i][j] += A[i][k] * B[k][j];
//             }
//         }
//     }
// }

// int main() {
//     int n;
//     printf("Enter matrix size (n x n): ");
//     scanf("%d", &n);

//     int A[n][n], B[n][n], C[n][n];

//     generateMatrix(n, A);
//     generateMatrix(n, B);

//     clock_t start = clock();
//     for (int i = 0; i < 1000; i++){
//         multiplyMatrices(n,A,B,C);
//     }
//     clock_t end = clock();

//     double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
//     printf("Time taken to multiply %d x %d matrix: %f seconds\n", n, n, time_taken);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void multiplyIterative(int n, int A[n][n], int B[n][n], int C[n][n]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
}

void addMatrix(int n, int A[n][n], int B[n][n], int C[n][n]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void subMatrix(int n, int A[n][n], int B[n][n], int C[n][n]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

void multiplyDAC(int n, int A[n][n], int B[n][n], int C[n][n]) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int newSize = n / 2;
    int A11[newSize][newSize], A12[newSize][newSize], A21[newSize][newSize], A22[newSize][newSize];
    int B11[newSize][newSize], B12[newSize][newSize], B21[newSize][newSize], B22[newSize][newSize];
    int C11[newSize][newSize], C12[newSize][newSize], C21[newSize][newSize], C22[newSize][newSize];
    int M1[newSize][newSize], M2[newSize][newSize], M3[newSize][newSize], M4[newSize][newSize];
    int M5[newSize][newSize], M6[newSize][newSize], M7[newSize][newSize], M8[newSize][newSize];

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];
            A22[i][j] = A[i + newSize][j + newSize];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];
            B22[i][j] = B[i + newSize][j + newSize];
        }
    }

    multiplyDAC(newSize, A11, B11, M1);
    multiplyDAC(newSize, A12, B21, M2);
    multiplyDAC(newSize, A11, B12, M3);
    multiplyDAC(newSize, A12, B22, M4);
    multiplyDAC(newSize, A21, B11, M5);
    multiplyDAC(newSize, A22, B21, M6);
    multiplyDAC(newSize, A21, B12, M7);
    multiplyDAC(newSize, A22, B22, M8);

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            C11[i][j] = M1[i][j] + M2[i][j];
            C12[i][j] = M3[i][j] + M4[i][j];
            C21[i][j] = M5[i][j] + M6[i][j];
            C22[i][j] = M7[i][j] + M8[i][j];
        }
    }

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            C[i][j] = C11[i][j];
            C[i][j + newSize] = C12[i][j];
            C[i + newSize][j] = C21[i][j];
            C[i + newSize][j + newSize] = C22[i][j];
        }
    }
}

void multiplyStrassen(int n, int A[n][n], int B[n][n], int C[n][n]) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int newSize = n / 2;
    int A11[newSize][newSize], A12[newSize][newSize], A21[newSize][newSize], A22[newSize][newSize];
    int B11[newSize][newSize], B12[newSize][newSize], B21[newSize][newSize], B22[newSize][newSize];
    int C11[newSize][newSize], C12[newSize][newSize], C21[newSize][newSize], C22[newSize][newSize];
    int M1[newSize][newSize], M2[newSize][newSize], M3[newSize][newSize], M4[newSize][newSize];
    int M5[newSize][newSize], M6[newSize][newSize], M7[newSize][newSize];
    int temp1[newSize][newSize], temp2[newSize][newSize];

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];
            A22[i][j] = A[i + newSize][j + newSize];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];
            B22[i][j] = B[i + newSize][j + newSize];
        }
    }

    // M1 = (A11 + A22) * (B11 + B22)
    addMatrix(newSize, A11, A22, temp1);
    addMatrix(newSize, B11, B22, temp2);
    multiplyStrassen(newSize, temp1, temp2, M1);

    // M2 = (A21 + A22) * B11
    addMatrix(newSize, A21, A22, temp1);
    multiplyStrassen(newSize, temp1, B11, M2);

    // M3 = A11 * (B12 - B22)
    subMatrix(newSize, B12, B22, temp2);
    multiplyStrassen(newSize, A11, temp2, M3);

    // M4 = A22 * (B21 - B11)
    subMatrix(newSize, B21, B11, temp2);
    multiplyStrassen(newSize, A22, temp2, M4);

    // M5 = (A11 + A12) * B22
    addMatrix(newSize, A11, A12, temp1);
    multiplyStrassen(newSize, temp1, B22, M5);

    // M6 = (A21 - A11) * (B11 + B12)
    subMatrix(newSize, A21, A11, temp1);
    addMatrix(newSize, B11, B12, temp2);
    multiplyStrassen(newSize, temp1, temp2, M6);

    // M7 = (A12 - A22) * (B21 + B22)
    subMatrix(newSize, A12, A22, temp1);
    addMatrix(newSize, B21, B22, temp2);
    multiplyStrassen(newSize, temp1, temp2, M7);

    // C matrices
    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            C11[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];
            C12[i][j] = M3[i][j] + M5[i][j];
            C21[i][j] = M2[i][j] + M4[i][j];
            C22[i][j] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
        }
    }

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            C[i][j] = C11[i][j];
            C[i][j + newSize] = C12[i][j];
            C[i + newSize][j] = C21[i][j];
            C[i + newSize][j + newSize] = C22[i][j];
        }
    }
}

int main() {
    int sizes[] = {2, 4, 8, 16, 32, 64, 128};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        int A[n][n], B[n][n], C[n][n];

        // Random initialization
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
                C[i][j] = 0;
            }

        // Iterative
        clock_t start = clock();
        for (int i = 0; i < 100; i++){
            multiplyIterative(n, A, B, C);
        }
        clock_t end = clock();
        printf("Iterative (n=%d): %f sec\n", n, (double)(end - start) / CLOCKS_PER_SEC);

        // Divide & Conquer
        start = clock();
        for (int i = 0; i < 100; i++){
            multiplyIterative(n, A, B, C);
        }
        end = clock();
        printf("Divide & Conquer (n=%d): %f sec\n", n, (double)(end - start) / CLOCKS_PER_SEC);

        // Strassen
        start = clock();
        for (int i = 0; i < 100; i++){
            multiplyIterative(n, A, B, C);
        }
        end = clock();
        printf("Strassen (n=%d): %f sec\n", n, (double)(end - start) / CLOCKS_PER_SEC);

        printf("\n");
    }

    return 0;
}
