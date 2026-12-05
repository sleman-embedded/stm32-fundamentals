#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814)

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps

void reset_handler(void)
{
    uint32_t step = 0;          // where we are in the pattern
    uint32_t unit = 200000;     // length of one step

    RCC_AHB1ENR |= (1 << 2);                                    // GPIOCEN
    GPIOC_MODER = (GPIOC_MODER & ~(0x3 << 26)) | (0x1 << 26);   // PC13 output

    while(1)
    {
        GPIOC_ODR ^= (1 << 13);
        for(volatile uint32_t i = 0; i < pattern[step]*unit; i++);

        step = (step + 1) % sizeof(pattern);
    }
}

/* stack pointer + reset vector */
__attribute__((section(".vectors")))
void *vectors[] = {
    (void *)0x20020000,     /* Initial SP: end of RAM (0x20000000 + 128 KB) */
    reset_handler           /* reset vector: first code to run */
};