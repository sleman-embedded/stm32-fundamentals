#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814)

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                          // where we are in the pattern

int main(void)
{

    RCC_AHB1ENR |= (1 << 2);                                    // GPIOCEN
    GPIOC_MODER = (GPIOC_MODER & ~(0x3 << 26)) | (0x1 << 26);   // PC13 output

    while(1)
    {
        GPIOC_ODR ^= (1 << 13);
        for(volatile uint32_t i = 0; i < pattern[step]*unit; i++);

        step = (step + 1) % sizeof(pattern);
    }
}
