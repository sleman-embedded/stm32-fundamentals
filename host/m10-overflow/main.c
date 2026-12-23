#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t start = 4294967290U;           // 6ms before the counter wraps
    uint32_t now = start + 10;              // 10 ms later: wraps to 4

    printf("start = %u\n", start);
    printf("now = %u\n", now);
    printf("now > start? %d\n", now > start);   // wrong question
    printf("now - start = %u\n", now - start);  // right answer: 10

    return 0;
}