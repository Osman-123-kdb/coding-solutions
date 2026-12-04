#include <stdlib.h>

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int m = matSize;
    int n = matColSize[0];
    int total = m * n;

    // If reshape is not possible, return a heap-allocated copy of mat
    if (total != r * c) {
        *returnSize = m;
        *returnColumnSizes = (int*)malloc(m * sizeof(int));
        int** ans = (int**)malloc(m * sizeof(int*));

        for (int i = 0; i < m; i++) {
            (*returnColumnSizes)[i] = n;
            ans[i] = (int*)malloc(n * sizeof(int));
            for (int j = 0; j < n; j++) {
                ans[i][j] = mat[i][j];
            }
        }
        return ans;
    }

    // Allocate reshaped matrix with r rows and c columns
    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** ans = (int**)malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        ans[i] = (int*)malloc(c * sizeof(int));
    }

    // Map flat index k in [0, total - 1] to 2D coordinates in both matrices
    for (int k = 0; k < total; k++) {
        ans[k / c][k % c] = mat[k / n][k % n];
    }

    return ans;
}