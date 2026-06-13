#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    char *s = malloc(16 * sizeof(char));   /* room for "Yonsei UIC" + '\0' */
    if (s == NULL) return 1;
    strcpy(s, "Yonsei");
    printf("%s (len %zu)\n", s, strlen(s));   /* 6 */
    strcat(s, " UIC");
    printf("%s (len %zu)\n", s, strlen(s));   /* 10 */
    free(s);
    return 0;
}
