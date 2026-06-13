/* 04 — Pointers & swap (lec5-7)  *** HIGH YIELD ***
 * Compile: gcc 04_pointers.c -o 04 && ./04
 *
 * TODO 1: make p point to x, then change x to 42 THROUGH the pointer (using *p).
 * TODO 2: implement void swap(int *a, int *b) that swaps the caller's variables.
 *         After swap(&m, &n), m and n must be exchanged.
 * TODO 3: write void fill(int *a, int n) that sets a[i] = i*10 for i in 0..n-1.
 */
#include <stdio.h>

/* TODO 2: void swap(int *a, int *b) { ... } */

/* TODO 3: void fill(int *a, int n) { ... } */

int main(void) {
    int x = 0;
    int *p = &x;
    /* TODO 1: use *p to set x to 42 */
    printf("x = %d (expect 42)\n", x);

    int m = 1, n = 9;
    /* swap(&m, &n); */
    printf("m=%d n=%d (expect 9 1)\n", m, n);

    int a[4];
    /* fill(a, 4); */
    /* print a -> expect 0 10 20 30 */
    return 0;
}
