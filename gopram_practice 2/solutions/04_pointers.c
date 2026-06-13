#include <stdio.h>
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
void fill(int *a, int n)  { for (int i = 0; i < n; i++) a[i] = i * 10; }
int main(void) {
    int x = 0;
    int *p = &x;
    *p = 42;
    printf("x = %d (expect 42)\n", x);

    int m = 1, n = 9;
    swap(&m, &n);
    printf("m=%d n=%d (expect 9 1)\n", m, n);

    int a[4];
    fill(a, 4);
    for (int i = 0; i < 4; i++) printf("%d ", a[i]);  /* 0 10 20 30 */
    printf("\n");
    return 0;
}
