/* 14 — strings in depth (lec10)  *** lots of exam traps ***
 * Compile: gcc 14_strings_depth.c -o 14 && ./14
 *
 * TODO 1: char date1[8] = "June 14";  modify date1[3] to 'a' and print.
 *         (Why can you modify date1 but NOT a  char *p = "June 14";  ?)
 * TODO 2: write int count_spaces(const char *s) using POINTER traversal
 *         (for (; *s; ++s) ...). Test on "a b c" -> 2.
 * TODO 3: compare two strings with strcmp. Show that  (str3 == str4)  is the
 *         WRONG way (it compares addresses). Use strcmp(...) == 0 instead.
 * TODO 4: safe copy with strncpy into a too-small buffer, then null-terminate.
 */
#include <stdio.h>
#include <string.h>

/* TODO 2: int count_spaces(const char *s) { ... } */

int main(void) {
    /* TODO 1 */

    /* TODO 2: printf("%d\n", count_spaces("a b c")); */

    /* TODO 3 */

    /* TODO 4 */

    return 0;
}
