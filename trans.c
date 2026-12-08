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
    if(N==32)
    {
        for(int j=0;j<M;j+=8)
            for(int i=0;i<N;++i)
            {
                int tmp[8];
                for(int k=j;k<M&&k<j+8;++k)
                    tmp[k-j]=A[i][k];
                for(int k=j;k<M&&k<j+8;++k)
                    B[k][i]=tmp[k-j];
            }
    }
    else if(N==64)
    {
        for(int j=0;j<M;j+=8)
            for(int i=0;i<N;i+=8)
            {
                int t0,t1,t2,t3,t4,t5,t6,t7,t8,t9,ta,tb;
                t0=A[i][j];
                t1=A[i][j+1];
                t2=A[i][j+2];
                t3=A[i][j+3];
                t4=A[i][j+4];
                t5=A[i][j+5];
                t6=A[i][j+6];
                t7=A[i][j+7];
                t8=A[i+1][j];
                t9=A[i+1][j+1];
                ta=A[i+1][j+2];
                tb=A[i+1][j+3];
                B[j][i]=t0;
                B[j+1][i]=t1;
                B[j+2][i]=t2;
                B[j+3][i]=t3;
                B[j][i+7]=t4;
                B[j+1][i+7]=t5;
                B[j+2][i+7]=t6;
                B[j+3][i+7]=t7;
                B[j][i+1]=t8;
                B[j+1][i+1]=t9;
                B[j+2][i+1]=ta;
                B[j+3][i+1]=tb;

                t0=A[i+2][j];
                t1=A[i+2][j+1];
                t2=A[i+2][j+2];
                t3=A[i+2][j+3];
                t4=A[i+1][j+4];
                t5=A[i+1][j+5];
                t6=A[i+1][j+6];
                t7=A[i+1][j+7];
                t8=A[i+2][j+4];
                t9=A[i+2][j+5];
                ta=A[i+2][j+6];
                tb=A[i+2][j+7];
                B[j][i+2]=t0;
                B[j+1][i+2]=t1;
                B[j+2][i+2]=t2;
                B[j+3][i+2]=t3;

                t0=A[i+3][j];
                t1=A[i+3][j+1];
                t2=A[i+3][j+2];
                t3=A[i+3][j+3];
                B[j][i+3]=t0;
                B[j+1][i+3]=t1;
                B[j+2][i+3]=t2;
                B[j+3][i+3]=t3;

                t0=A[i+4][j];
                t1=A[i+4][j+1];
                t2=A[i+4][j+2];
                t3=A[i+4][j+3];
                B[j][i+4]=t0;
                B[j+1][i+4]=t1;
                B[j+2][i+4]=t2;
                B[j+3][i+4]=t3;

                t0=A[i+5][j];
                t1=A[i+5][j+1];
                t2=A[i+5][j+2];
                t3=A[i+5][j+3];
                B[j][i+5]=t0;
                B[j+1][i+5]=t1;
                B[j+2][i+5]=t2;
                B[j+3][i+5]=t3;

                t0=A[i+6][j];
                t1=A[i+6][j+1];
                t2=A[i+6][j+2];
                t3=A[i+6][j+3];
                B[j][i+6]=t0;
                B[j+1][i+6]=t1;
                B[j+2][i+6]=t2;
                B[j+3][i+6]=t3;

                t0=A[i+7][j];
                t1=A[i+7][j+1];
                t2=A[i+7][j+2];
                t3=A[i+7][j+3];
                t0^=B[j][i+7];B[j][i+7]^=t0;t0^=B[j][i+7];
                t1^=B[j+1][i+7];B[j+1][i+7]^=t1;t1^=B[j+1][i+7];
                t2^=B[j+2][i+7];B[j+2][i+7]^=t2;t2^=B[j+2][i+7];
                t3^=B[j+3][i+7];B[j+3][i+7]^=t3;t3^=B[j+3][i+7];
                B[j+4][i]=t0;
                B[j+5][i]=t1;
                B[j+6][i]=t2;
                B[j+7][i]=t3;
                B[j+4][i+1]=t4;
                B[j+5][i+1]=t5;
                B[j+6][i+1]=t6;
                B[j+7][i+1]=t7;
                B[j+4][i+2]=t8;
                B[j+5][i+2]=t9;
                B[j+6][i+2]=ta;
                B[j+7][i+2]=tb;

                t4=A[i+3][j+4];
                t5=A[i+3][j+5];
                t6=A[i+3][j+6];
                t7=A[i+3][j+7];
                t8=A[i+4][j+4];
                t9=A[i+4][j+5];
                ta=A[i+4][j+6];
                tb=A[i+4][j+7];
                B[j+4][i+3]=t4;
                B[j+5][i+3]=t5;
                B[j+6][i+3]=t6;
                B[j+7][i+3]=t7;
                B[j+4][i+4]=t8;
                B[j+5][i+4]=t9;
                B[j+6][i+4]=ta;
                B[j+7][i+4]=tb;

                t0=A[i+5][j+4];
                t1=A[i+5][j+5];
                t2=A[i+5][j+6];
                t3=A[i+5][j+7];
                t4=A[i+6][j+4];
                t5=A[i+6][j+5];
                t6=A[i+6][j+6];
                t7=A[i+6][j+7];
                t8=A[i+7][j+4];
                t9=A[i+7][j+5];
                ta=A[i+7][j+6];
                tb=A[i+7][j+7];
                B[j+4][i+5]=t0;
                B[j+5][i+5]=t1;
                B[j+6][i+5]=t2;
                B[j+7][i+5]=t3;
                B[j+4][i+6]=t4;
                B[j+5][i+6]=t5;
                B[j+6][i+6]=t6;
                B[j+7][i+6]=t7;
                B[j+4][i+7]=t8;
                B[j+5][i+7]=t9;
                B[j+6][i+7]=ta;
                B[j+7][i+7]=tb;
            }
    }
    else
    {
        for(int j=0;j<M;j+=16)
            for(int i=0;i<N;++i)
                for(int k=j;k<M&&k<j+16;++k)
                    B[k][i]=A[i][k];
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
    // registerTransFunction(trans, trans_desc);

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

