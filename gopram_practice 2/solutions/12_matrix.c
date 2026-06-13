#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int rows = 3, cols = 4;
    int **m = malloc(rows * sizeof(int*));
    if (m == NULL) return 1;
    for (int i = 0; i < rows; i++) {
        m[i] = malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) m[i][j] = i * cols + j;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%2d ", m[i][j]);
        printf("\n");
    }
    for (int i = 0; i < rows; i++) free(m[i]);
    free(m);
    return 0;
}
