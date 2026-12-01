// counter.c: one module with every kind of symbol
#include <stdio.h>

int count = 5;                 // initialized global
int total;                     // global, no initializer
static int calls;              // file-local: static
const char greeting[] = "hi";  // read-only data

void bump(int n)               // a global function
{
    calls++;
    count += n;
    total += n;
    printf("%s %d (call %d)\n", greeting, count, calls);
}
