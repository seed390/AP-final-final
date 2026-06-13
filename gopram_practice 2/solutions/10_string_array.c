#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    const char *src[3] = {"Umberto", "Daphne", "Deliang"};
    char **names = malloc(3 * sizeof(char*));
    if (names == NULL) return 1;
    for (int i = 0; i < 3; i++) {
        names[i] = malloc((strlen(src[i]) + 1) * sizeof(char));
        strcpy(names[i], src[i]);
    }
    for (int i = 0; i < 3; i++) printf("%s\n", names[i]);

    for (int i = 0; i < 3; i++) free(names[i]);  /* rows first */
    free(names);                                  /* then the array */
    return 0;
}
