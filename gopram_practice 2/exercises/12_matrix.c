/* 12 — dynamic 2D matrix (lec9_5)
 * Compile: gcc 12_matrix.c -o 12 && ./12
 *
 * Build a rows x cols matrix on the heap using an array of row pointers (int**).
 *
 * TODO 1: int **m = malloc(rows * sizeof(int*)); then malloc each row (cols ints).
 * TODO 2: fill m[i][j] = i*cols + j and print as a grid.
 * TODO 3: free each row, then free m.  (rows=3, cols=4)
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int rows = 3, cols = 4;
    /* TODO 1-3 */
    return 0;
}
