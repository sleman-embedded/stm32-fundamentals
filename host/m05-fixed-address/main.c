#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t x = 0;
    uint32_t *p = (uint32_t *)0x40023830;   /* RCC_AHB1ENR on the F411 */

    printf("&x = %p\n", (void *)&x);
    printf("p  = %p\n", (void *)p);
    fflush(stdout);                         /* print before a crash */

    *p = 4;                                 /* GPIOCEN on the chip */
    printf("done\n");

    return 0;
}