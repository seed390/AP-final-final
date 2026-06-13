#include <stdio.h>
enum Weekday { MON, TUE, WED, THU, FRI };
typedef union { int integer; float fp; } Value;
int main(void) {
    printf("TUE = %d\n", TUE);                 /* 1 */

    Value v;
    v.integer = 65;
    printf("sizeof(Value) = %zu, integer = %d\n", sizeof(Value), v.integer);
    v.fp = 3.14f;                               /* overwrites the same memory */
    printf("fp = %.2f (reading .integer now would be garbage)\n", v.fp);
    return 0;
}
