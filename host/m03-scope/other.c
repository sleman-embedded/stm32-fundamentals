#include <stdio.h>

static int total = 100;

void other_print(void)
{
    printf("total in other.c = %d\n", total);
}