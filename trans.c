/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int b_size;
    if(N == 32 && M == 32){
        b_size = 8;
        for (int i0 = 0; i0 < 32; i0 += 8) {
            for (int j0 = 0; j0 < 32; j0 += 8) {
                for (int i = i0; i < i0 + 8; i++) {
                    int diagonal = 0;

                    for (int j = j0; j < j0 + 8; j++) {
                        if (i == j) {
                            diagonal = A[i][j];
                        } else {
                            B[j][i] = A[i][j];
                        }
                    }

                    if (i0 == j0) {
                        B[i][i] = diagonal;
                    }
                }
            }
        }
        return;
    }

    if (M == 64 && N == 64) {
        for (int i0 = 0; i0 < 64; i0 += 8) {
            for (int j0 = 0; j0 < 64; j0 += 8) {
                for (int k = 0; k < 4; k++) {
                    int a0 = A[i0 + k][j0 + 0];
                    int a1 = A[i0 + k][j0 + 1];
                    int a2 = A[i0 + k][j0 + 2];
                    int a3 = A[i0 + k][j0 + 3];
                    int a4 = A[i0 + k][j0 + 4];
                    int a5 = A[i0 + k][j0 + 5];
                    int a6 = A[i0 + k][j0 + 6];
                    int a7 = A[i0 + k][j0 + 7];

                    B[j0 + 0][i0 + k]     = a0;
                    B[j0 + 1][i0 + k]     = a1;
                    B[j0 + 2][i0 + k]     = a2;
                    B[j0 + 3][i0 + k]     = a3;
                    B[j0 + 0][i0 + k + 4] = a4;
                    B[j0 + 1][i0 + k + 4] = a5;
                    B[j0 + 2][i0 + k + 4] = a6;
                    B[j0 + 3][i0 + k + 4] = a7;
                }

                for (int k = 0; k < 4; k++) {
                    int a0 = B[j0 + k][i0 + 4];
                    int a1 = B[j0 + k][i0 + 5];
                    int a2 = B[j0 + k][i0 + 6];
                    int a3 = B[j0 + k][i0 + 7];

                    int a4 = A[i0 + 4][j0 + k];
                    int a5 = A[i0 + 5][j0 + k];
                    int a6 = A[i0 + 6][j0 + k];
                    int a7 = A[i0 + 7][j0 + k];

                    B[j0 + k][i0 + 4] = a4;
                    B[j0 + k][i0 + 5] = a5;
                    B[j0 + k][i0 + 6] = a6;
                    B[j0 + k][i0 + 7] = a7;

                    B[j0 + k + 4][i0 + 0] = a0;
                    B[j0 + k + 4][i0 + 1] = a1;
                    B[j0 + k + 4][i0 + 2] = a2;
                    B[j0 + k + 4][i0 + 3] = a3;
                }

                for (int k = 4; k < 8; k++) {
                    for (int l = 4; l < 8; l++) {
                        B[j0 + l][i0 + k] = A[i0 + k][j0 + l];
                    }
                }
            }
        }
        return;
    }

    if(N == 67 && M == 61){
        b_size = 16;
        for (int i0 = 0; i0 < N; i0 += b_size) {
            for (int j0 = 0; j0 < M; j0 += b_size) {
                for (int i = i0; i < i0 + b_size && i < N; i++) {
                    for (int j = j0; j < j0 + b_size && j < M; j++) {
                        B[j][i] = A[i][j];
                    }
                }
            }
        }
        return;
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

