#include <stdio.h>
#include <string.h>
int count_spaces(const char *s) {
    int count = 0;
    for (; *s != '\0'; ++s) if (*s == ' ') ++count;
    return count;
}
int main(void) {
    char date1[8] = "June 14";   /* a modifiable array copy */
    date1[3] = 'a';              /* OK: arrays are modifiable */
    printf("%s\n", date1);       /* Juna 14 */
    /* char *p = "June 14"; p[3]='a';  would CRASH (read-only literal) */

    printf("spaces in \"a b c\" = %d\n", count_spaces("a b c"));  /* 2 */

    char str3[] = "abcd";
    char str4[] = "abcd";
    printf("str3==str4 (addresses): %s\n", (str3 == str4) ? "true" : "false");
    printf("strcmp==0 (contents):   %s\n", (strcmp(str3, str4) == 0) ? "equal" : "diff");

    char dst[3];
    strncpy(dst, "abcd", sizeof(dst) - 1);
    dst[sizeof(dst) - 1] = '\0';   /* strncpy may not null-terminate */
    printf("safe copy: %s\n", dst); /* ab */
    return 0;
}
