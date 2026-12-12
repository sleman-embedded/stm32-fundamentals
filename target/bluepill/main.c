#include <stdint.h>

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR   (*(volatile uint32_t *)0x4001100C)

const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit = 100000;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

static void led_init(void)
{
    RCC_APB2ENR |= (1 << 4);                                /* IOPCEN */
    GPIOC_CRH = (GPIOC_CRH & ~(0xF << 20)) | (0x2 << 20);   /* PC13 output 2MHz push-pull */
}

static void led_toggle(void)
{
    GPIOC_ODR ^= (1 << 13);
}

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void hard_fault_handler(void)
{
    while(1)                    /* fast blink: something went wrong */
    {
        led_toggle();
        delay(25000);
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
