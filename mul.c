/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int acc[8];        /* 8 ints: accumulators for row i0          */
    int a;             /* 1 int : A[i0+r][k], loaded once per (r,k) */
    int sj0;           /* 1 int : scratch column in row i0 + 2      */
    int nj;            /* 1 int : columns in this 8-wide tile       */
    int use_scratch;   /* 1 int : is row i0 + 1 kept in the scratch */

    for (int i0 = 0; i0 < N; i0 += 2) {
        for (int j0 = 0; j0 < N; j0 += 8) {
            nj = N - j0 < 8 ? N - j0 : 8;
            use_scratch = (i0 + 2 < N) && (N >= 8);
            sj0 = use_scratch ? ((j0 / 8 + 1) % (N / 8)) * 8 : j0;

            for (int j = 0; j < 8; j++)
                acc[j] = 0;
            if (use_scratch)
                for (int j = 0; j < nj; j++)
                    C[i0 + 2][sj0 + j] = 0;

            for (int k = 0; k < M; k++) {
                a = A[i0][k];
                for (int j = 0; j < nj; j++)
                    acc[j] += a * B[k][j0 + j];

                if (i0 + 1 < N) {
                    a = A[i0 + 1][k];
                    if (use_scratch) {
                        for (int j = 0; j < nj; j++)
                            C[i0 + 2][sj0 + j] += a * B[k][j0 + j];
                    } else if (k == 0) {
                        for (int j = 0; j < nj; j++)
                            C[i0 + 1][j0 + j] = a * B[k][j0 + j];
                    } else {
                        for (int j = 0; j < nj; j++)
                            C[i0 + 1][j0 + j] += a * B[k][j0 + j];
                    }
                }
            }

            for (int j = 0; j < nj; j++)
                C[i0][j0 + j] = acc[j];
            if (use_scratch)
                for (int j = 0; j < nj; j++)
                    C[i0 + 1][j0 + j] = C[i0 + 2][sj0 + j];
        }
    }
    return;
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
