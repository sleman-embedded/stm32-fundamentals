#include <stdint.h>

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004)
#define GPIOC_ODR   (*(volatile uint32_t *)0x4001100C)
#define GPIOC_BSRR  (*(volatile uint32_t *)0x40011010)

const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit = 100000;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

/* LED on PC13, active low (Bluepill schematic) */
static void led_init(void)
{
    RCC_APB2ENR |= (1U << 4);       /* IOPCEN = 1: clock on */
    GPIOC_CRH &= ~(0xFU << 20);     /* CNF13, MODE13: clear the field */
    GPIOC_CRH |= (0x2U << 20);      /* CNF13 = 00, MODE13 = 10: output 2 MHz */
}

static void led_toggle(void)
{
    GPIOC_ODR ^= (1U << 13);        /* ODR13: PC13 high or low */
}

static void led_on(void)
{
    GPIOC_BSRR = (1U << (13 + 16)); /* BR13: PC13 low, LED on */
}

static void led_off(void)
{
    GPIOC_BSRR = (1U << 13);        /* BS13: PC13 high, LED off */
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
        if(step % 2 == 0)
        {
            led_off();
        }
        else
        {
            led_on();
        }
        delay(pattern[step] * unit);
        step = (step + 1) % sizeof(pattern);
    }
}
