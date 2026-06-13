#include <stdio.h>
#include <stdlib.h>
int add(int x, int y) { return x + y; }
int mul(int x, int y) { return x * y; }
int cmp(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);   /* ascending; reverse for descending */
}
int main(void) {
    int (*ops[2])(int,int) = {add, mul};
    printf("add(6,7)=%d  mul(6,7)=%d\n", ops[0](6,7), ops[1](6,7));

    int arr[] = {10, 5, 15, 12, 90, 60};
    int n = sizeof(arr) / sizeof(arr[0]);
    qsort(arr, n, sizeof(int), cmp);
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");                /* 5 10 12 15 60 90 */
    return 0;
}
