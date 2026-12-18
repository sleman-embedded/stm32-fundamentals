#include <stdio.h>
#include "calc.h"

int main(void)
{
    printf("add: %d\n", add(2, 3));
    printf("average: %d\n", average(4, 8));
    printf("add: %d\n", add(10, 20));

    printf("calls: %d\n", calls);

    return 0;
}