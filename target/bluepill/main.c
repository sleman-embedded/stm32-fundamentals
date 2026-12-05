#include <stdint.h>

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR   (*(volatile uint32_t *)0x4001100C)

uint32_t delay = 100000;    /* a global variable */

void reset_handler(void)
{
    RCC_APB2ENR |= (1 << 4);                                /* IOPCEN */
    GPIOC_CRH = (GPIOC_CRH & ~(0xF << 20)) | (0x2 << 20);   /* PC13 output 2MHz push-pull */

    while(1)
    {
        GPIOC_ODR ^= (1 << 13);
        for (volatile uint32_t i = 0; i < delay; i++);

        delay = delay + 100000;     /* slower every time */
        if(delay > 1000000)
        {
            delay = 100000;         /* back to fast */
        }
    }
}

/* stack pointer + reset vector */
__attribute__((section(".vectors")))
void *vectors[] = {
    (void *)0x20005000,     /* initial SP: end of RAM (0x20000000 + 20 KB) */
    reset_handler           /* reset vector: first code to run */
};