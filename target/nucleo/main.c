#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014)

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

int main(void)
{
    RCC_AHB1ENR |= (1 << 0);                                    // GPIOAEN
    GPIOA_MODER = (GPIOA_MODER & ~(0x3 << 10)) | (0x1 << 10);   // PA5 output

    while(1)
    {
        GPIOA_ODR ^= (1 << 5);
        for(volatile uint32_t i = 0; i < pattern[step]*unit; i++);

        step = (step + 1) % sizeof(pattern);
    }
}
