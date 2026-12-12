#include <stdio.h>
#include <stdint.h>

int main(void)
{
    printf("counting...\n");

    for(volatile uint32_t i = 0; i < 1000000000; i++)
    {
    }

    printf("done\n");

    return 0;
}