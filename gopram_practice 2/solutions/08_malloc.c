#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int n = 5;
    int *a = (int*)malloc(n * sizeof(int));
    if (a == NULL) { printf("alloc failed\n"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    a = realloc(a, 10 * sizeof(int));
    if (a == NULL) { printf("realloc failed\n"); return 1; }
    for (int i = 5; i < 10; i++) a[i] = i * i;
    for (int i = 0; i < 10; i++) printf("%d ", a[i]);
    printf("\n");

    free(a);
    a = NULL;

    int *z = (int*)calloc(5, sizeof(int));
    if (z == NULL) { return 1; }
    for (int i = 0; i < 5; i++) printf("%d ", z[i]);  /* all 0 */
    printf("\n");
    free(z);
    return 0;
}
