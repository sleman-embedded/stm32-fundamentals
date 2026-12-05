#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /* the classic types: the size depends on the machine */
    printf("char        %d\n", (int)sizeof(char));
    printf("short       %d\n", (int)sizeof(short));
    printf("int         %d\n", (int)sizeof(int));
    printf("long        %d\n", (int)sizeof(long));
    printf("long long   %d\n", (int)sizeof(long long));

    /* stdint.h: the size is the name */
    printf("uint8_t     %d\n", (int)sizeof(uint8_t));
    printf("uint16_t    %d\n", (int)sizeof(uint16_t));
    printf("uint32_t    %d\n", (int)sizeof(uint32_t));
    printf("uint64_t    %d\n", (int)sizeof(uint64_t));

    return 0;
}