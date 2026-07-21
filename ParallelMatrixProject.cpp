#include <iostream>
#include <omp.h>
#include <iomanip>

using namespac std;

// --------------------------------------------------------
// Memory Management Functions
// --------------------------------------------------------

int** allocateMatrix(int n) {
    int** M = new int* [n];
    for (int i = 0; i < n; i++) {
        M[i] = new int[n];
    }
    return M;
}

void freeMatrix(int** M, int n) {
    for (int i = 0; i < n; i++) {
        delete[] M[i];
    }
    delete[] M;
}

void fillMatrix(int** M, int n, int value) {
    int i, j;
    // Parallelize initialization
#pragma omp parallel for private(i, j)
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            M[i][j] = value;
        }
    }
}

// --------------------------------------------------------
// Parallel Matrix Operations
// --------------------------------------------------------

// 1. Matrix Sum
long long matrixSum(int** A, int n) {
    long long sum = 0;
    int i, j;

    // Use reduction to safely calculate total sum
#pragma omp parallel for private(i, j) reduction(+:sum)
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            sum += A[i][j];
        }
    }
    return sum;
}

// 2. Matrix Maximum Element
int matrixMax(int** A, int n) {
    int global_max = -2147483647;

#pragma omp parallel
    {
        // Private local max for each thread
        int local_max = -2147483647;
        int i, j;

#pragma omp for
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (A[i][j] > local_max) {
                    local_max = A[i][j];
                }
            }
        }

        // Update global max safely
#pragma omp critical
        {
            if (local_max > global_max) {
                global_max = local_max;
            }
        }
    }
    return global_max;
}

// 3. Matrix Multiplication
void matrixMultiply(int** A, int** B, int** C, int n) {
    int i, j, k;

    // Distribute rows (i) among threads
#pragma omp parallel for private(i, j, k)
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            int local_sum = 0;
            for (k = 0; k < n; k++) {
                local_sum += A[i][k] * B[k][j];
            }
            C[i][j] = local_sum;
        }
    }
}

// --------------------------------------------------------
// Main Function
// --------------------------------------------------------
int main() {
    int n;
    cout << "=== Parallel Matrix Operations Benchmark ===\n";
    cout << "Enter Matrix Size (Example: 1500 or 3000): ";
    cin >> n;

    cout << "\nAllocating memory...\n";
    int** A = allocateMatrix(n);
    int** B = allocateMatrix(n);
    int** C = allocateMatrix(n);

    cout << "Initializing matrices...\n";
    fillMatrix(A, n, 1);
    fillMatrix(B, n, 2);

    cout << "\nStarting Performance Test for N=" << n << "\n";
    cout << "------------------------------------------------------------------\n";
    cout << " Threads | Sum Time (s) | Max Time (s) | Mul Time (s) | Total (s)\n";
    cout << "------------------------------------------------------------------\n";

    int thread_counts[] = { 1, 2, 4, 8 };

    for (int t = 0; t < 4; t++) {
        int num_threads = thread_counts[t];
        omp_set_num_threads(num_threads);

        // 1. Sum
        double start = omp_get_wtime();
        long long sum = matrixSum(A, n);
        double end = omp_get_wtime();
        double time_sum = end - start;

        // 2. Max
        start = omp_get_wtime();
        int mx = matrixMax(A, n);
        end = omp_get_wtime();
        double time_max = end - start;

        // 3. Multiplication
        start = omp_get_wtime();
        matrixMultiply(A, B, C, n);
        end = omp_get_wtime();
        double time_mul = end - start;

        double total_time = time_sum + time_max + time_mul;

        cout << setw(5) << num_threads << "    | "
            << fixed << setprecision(4) << time_sum << "        | "
            << time_max << "        | "
            << time_mul << "        | "
            << total_time << endl;
    }
    cout << "------------------------------------------------------------------\n";

    freeMatrix(A, n);
    freeMatrix(B, n);
    freeMatrix(C, n);

    system("pause");
    return 0;
}