#include <stdio.h>
#include <string.h>
typedef struct { int number; char name[32]; int on_hand; } Part;
int main(void) {
    Part p = {528, "SSD", 10};
    printf("%d %s %d\n", p.number, p.name, p.on_hand);

    Part *pp = &p;
    pp->on_hand = 12;
    printf("%d %s %d\n", pp->number, pp->name, pp->on_hand);
    return 0;
}
