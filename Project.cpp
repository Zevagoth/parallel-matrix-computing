#include <iostream>
using namespace std;

// Allocate n×n matrix
int** allocateMatrix(int n) {
    int** M = new int* [n];
    for (int i = 0; i < n; i++) {
        M[i] = new int[n];
    }
    return M;
}

// Free matrix memory
void freeMatrix(int** M, int n) {
    for (int i = 0; i < n; i++) {
        delete[] M[i];
    }
    delete[] M;
}

// Initialize matrix with a fixed value
void fillMatrix(int** M, int n, int value) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M[i][j] = value;
        }
    }
}

// Matrix Sum
long long matrixSum(int** A, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            sum += A[i][j];
        }
    }
    return sum;
}

// Matrix Maximum Element
int matrixMax(int** A, int n) {
    int mx = A[0][0];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (A[i][j] > mx) {
                mx = A[i][j];
            }
        }
    }
    return mx;
}

// Matrix Multiplication C = A × B
void matrixMultiply(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {

    // use 1500, and 3000
    int n = 3000;

    int** A = allocateMatrix(n);
    int** B = allocateMatrix(n);
    int** C = allocateMatrix(n);

    fillMatrix(A, n, 1);
    fillMatrix(B, n, 2);

    long long sum = matrixSum(A, n);
    cout << "Matrix Sum = " << sum << endl;

    int mx = matrixMax(A, n);
    cout << "Matrix Max = " << mx << endl;

    matrixMultiply(A, B, C, n);
    cout << "Matrix Multiplication Completed." << endl;

    freeMatrix(A, n);
    freeMatrix(B, n);
    freeMatrix(C, n);

    return 0;
}
