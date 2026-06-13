#include <stdio.h>
int main(void) {
    int arr[5];
    for (int i = 0; i < 5; i++) arr[i] = i * i;
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");

    int max = arr[0];
    for (int i = 1; i < 5; i++) if (arr[i] > max) max = arr[i];
    printf("max = %d\n", max);

    int m[2][3];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            m[i][j] = i * 3 + j;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) printf("%2d ", m[i][j]);
        printf("\n");
    }
    return 0;
}
