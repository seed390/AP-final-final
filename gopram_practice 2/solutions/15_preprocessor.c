#include <stdio.h>
#define PI (3.14159)
#define TWO_PI (2 * PI)             /* parentheses matter: 360/TWO_PI */
#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define DEBUG 1
int main(void) {
    printf("360 / TWO_PI = %f\n", 360 / TWO_PI);
    printf("MAX(4,3) = %d\n", MAX(4, 3));
    printf("MAX(4.3,3.5) = %f\n", MAX(4.3, 3.5));

    int a = 3, b = 4;
    int c = MAX(++a, ++b);     /* the larger arg is evaluated TWICE */
    printf("c=%d a=%d b=%d (b incremented twice -> a=4,b=6,c=6)\n", c, a, b);

#if DEBUG
    printf("debug build\n");
#else
    /* nothing */
#endif
    return 0;
}
