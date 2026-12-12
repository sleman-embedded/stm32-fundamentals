#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014)

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

static void led_init(void)
{
    RCC_AHB1ENR |= (1 << 0);                                    // GPIOAEN
    GPIOA_MODER = (GPIOA_MODER & ~(0x3 << 10)) | (0x1 << 10);   // PA5 output
}

static void led_toggle(void)
{
    GPIOA_ODR ^= (1 << 5);
}

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void hard_fault_handler(void)
{
    while(1)                    // fast blink: something went wrong
    {
        led_toggle();
        delay(50000);
    }
}

int main(void)
{
    led_init();

    while(1)
    {
        led_toggle();
        delay(pattern[step] * unit);
        step = (step + 1) % sizeof(pattern);
    }
}
