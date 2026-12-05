#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /* ranges */
    printf("uint8_t:  0 to %d\n",  UINT8_MAX);
    printf("int8_t:   %d to %d\n", INT8_MIN, INT8_MAX);
    printf("uint32_t: 0 to %u\n",  UINT32_MAX);
    printf("int32_t:  %d to %d\n", INT32_MIN, INT32_MAX);

    /* overflow: it wraps around */
    uint8_t u = 255;
    u = u + 1;
    printf("255 + 1 = %d\n", u);

    int8_t s = 127;
    s = s + 1;
    printf("127 + 1 = %d\n", s);

    /* -1 is all ones (two's complement)*/
    uint8_t ones = -1;
    printf("-1 as uint8_t = %d\n", ones);

    /* signed vs unsigned */
    int a = -1;
    unsigned int b = 1;

    if(a < b)
    {
        printf("-1 < 1\n");
    }
    else 
    {
        printf("-1 > 1 ?!");
    }

    return 0;
}