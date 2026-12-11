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
#define LOAD_A(kk)                                  \
    a0 = A[i][(kk)];     a1 = A[i][(kk) + 1];       \
    a2 = A[i][(kk) + 2]; a3 = A[i][(kk) + 3];

#define DOT(kk, c)                                              \
    (a0 * B[(kk)][j + (c)]     + a1 * B[(kk) + 1][j + (c)] +    \
     a2 * B[(kk) + 2][j + (c)] + a3 * B[(kk) + 3][j + (c)])

#define CALC(kk)                                    \
    t0 = DOT(kk, 0); t1 = DOT(kk, 1);               \
    t2 = DOT(kk, 2); t3 = DOT(kk, 3);               \
    t4 = DOT(kk, 4); t5 = DOT(kk, 5);               \
    t6 = DOT(kk, 6); t7 = DOT(kk, 7);

void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k;
    int a0, a1, a2, a3;
    int t0, t1, t2, t3, t4, t5, t6, t7;

    /* 第一轮：只用 B 的第 0~3 行，对 C 直接赋值（C 初值是随机的） */
    for (i = 0; i < N; i++) {
        LOAD_A(0)
        for (j = 0; j < N; j += 8) {
            CALC(0)
            C[i][j]     = t0; C[i][j + 1] = t1;
            C[i][j + 2] = t2; C[i][j + 3] = t3;
            C[i][j + 4] = t4; C[i][j + 5] = t5;
            C[i][j + 6] = t6; C[i][j + 7] = t7;
        }
    }

    /* 之后每轮用 B 的 4 行，对 C 累加 */
    for (k = 4; k < M; k += 4) {
        for (i = 0; i < N; i++) {
            LOAD_A(k)
            for (j = 0; j < N; j += 8) {
                CALC(k)
                C[i][j]     += t0; C[i][j + 1] += t1;
                C[i][j + 2] += t2; C[i][j + 3] += t3;
                C[i][j + 4] += t4; C[i][j + 5] += t5;
                C[i][j + 6] += t6; C[i][j + 7] += t7;
            }
        }
    }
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
