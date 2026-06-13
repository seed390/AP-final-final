#include <stdio.h>
typedef struct { int number; char name[32]; int on_hand; } Part;
void print_part(Part p) { printf("%-4d %-10s %d\n", p.number, p.name, p.on_hand); }
int main(void) {
    Part list[3] = {
        {528, "SSD", 10},
        {914, "Keyboard", 20},
        {302, "Mouse", 5},
    };
    for (int i = 0; i < 3; i++) print_part(list[i]);
    return 0;
}
