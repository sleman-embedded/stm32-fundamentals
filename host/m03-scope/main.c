#include <stdio.h>

int total = 0;              /* global: every function sees it */

void count_calls(void)
{
    int local = 0;          /* local: created on each call */
    static int calls = 0;   /* static local: keeps its value */

    local++;
    calls++;
    total++;
    printf("local = %d, calls = %d, total = %d\n", local, calls, total);
}

void other_print(void);     /* lives in other.c */

int main(void)
{
    count_calls();
    count_calls();
    count_calls();

    other_print();

    return 0;
}