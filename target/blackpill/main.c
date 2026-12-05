#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814)

uint32_t delay = 200000;    // a global variable

void reset_handler(void)
{
    RCC_AHB1ENR |= (1 << 2);                                    // GPIOCEN
    GPIOC_MODER = (GPIOC_MODER & ~(0x3 << 26)) | (0x1 << 26);   // PC13 output

    while(1)
    {
        GPIOC_ODR ^= (1 << 13);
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
    (void *)0x20020000,     /* Initial SP: end of RAM (0x20000000 + 128 KB) */
    reset_handler           /* reset vector: first code to run */
};