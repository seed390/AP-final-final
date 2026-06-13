/* 13 — function pointers + qsort (lec9_6)
 * Compile: gcc 13_funcptr_qsort.c -o 13 && ./13
 *
 * TODO 1: write int add(int,int) and int mul(int,int). Make an array of function
 *         pointers  int (*ops[2])(int,int) = {add, mul};  call each on (6,7).
 * TODO 2: write int cmp(const void*, const void*) for ASCENDING int order.
 * TODO 3: qsort int arr[] = {10,5,15,12,90,60} and print it sorted.
 *         (For DESCENDING, swap the operands in cmp — try both.)
 */
#include <stdio.h>
#include <stdlib.h>

/* TODO 1: add, mul */
/* TODO 2: cmp */

int main(void) {
    /* TODO 1: array of function pointers, call ops[0](6,7), ops[1](6,7) */

    int arr[] = {10, 5, 15, 12, 90, 60};
    int n = sizeof(arr) / sizeof(arr[0]);
    /* TODO 3: qsort(arr, n, sizeof(int), cmp); then print */
    (void)n;
    return 0;
}
