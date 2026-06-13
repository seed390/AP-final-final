#include <stdio.h>
int main(void) {
    for (int i = 1; i <= 10; i++) printf("%d ", i);
    printf("\n");

    for (int i = 1; i <= 20; i++) {
        if (i % 2 != 0) continue;
        printf("%d ", i);
    }
    printf("\n");

    int sum = 0, i = 1;
    while (i <= 100) { sum += i; i++; }
    printf("sum 1..100 = %d\n", sum);   /* 5050 */
    return 0;
}
