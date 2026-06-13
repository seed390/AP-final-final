#include <stdio.h>
int fact(int n) { return (n <= 1) ? 1 : n * fact(n - 1); }
int fib(int n)  { return (n < 2) ? n : fib(n - 1) + fib(n - 2); }
int main(void) {
    printf("fact(5) = %d\n", fact(5));   /* 120 */
    printf("fib(10) = %d\n", fib(10));   /* 55  */
    return 0;
}
