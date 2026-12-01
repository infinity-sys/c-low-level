// main.c: uses what counter.c defines
#include <stdio.h>

extern int count;              // defined somewhere else
void bump(int n);              // declared, not defined

int main(void)
{
    bump(2);
    bump(3);
    printf("count = %d\n", count);
    return 0;
}
