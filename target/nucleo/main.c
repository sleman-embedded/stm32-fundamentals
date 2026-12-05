#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014)

uint32_t delay = 200000;    // a global variable

void reset_handler(void)
{
    RCC_AHB1ENR |= (1 << 0);                                    // GPIOAEN
    GPIOA_MODER = (GPIOA_MODER & ~(0x3 << 10)) | (0x1 << 10);   // PA5 output

    while(1)
    {
        GPIOA_ODR ^= (1 << 5);
        for(volatile uint32_t i = 0; i < delay; i++);

        delay = delay + 200000;     // slower every time
        if(delay > 2000000)
        {
            delay = 200000;         // back to fast
        }
    }
}

/* stack pointer + reset vector */
__attribute__((section(".vectors")))
void *vectors[] = {
    (void *)0x20018000,     /* initial SP: end of RAM (0x20000000 + 96 KB) */
    reset_handler           /* reset vector: first code to run */
};