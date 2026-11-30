#include <stdio.h>

int main(void)
{
    int n = 255;

    printf("%d\n", n);      /* decimal: 255 */
    printf("%x\n", n);      /* hex: ff */
    printf("%X\n", n);      /* hex, upper case: FF */
    printf("0x%x\n", n);    /* hex with 0x: 0xff */
    printf("%08x\n", n);    /* 8 digits: 000000ff */

    /* numbers the blink */
    printf("0x%x\n", 0x40023800 + 0x30);       /* RCC_AHB1ENR */
    printf("0x%x\n", 1 << 13);                 /* PC13 */
    printf("%d\n", 1 << 13);
    printf("0x%x\n", 0x20000000 + 128 * 1024); /* end of RAM */

    printf("%d\n", 010); /* careful: octal! */

    return 0;
}