#include <stdint.h>

// addresses from the reference manual (RM0383): base + offset
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)  /* RCC   0x4002 3800 + 0x30 */
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)  /* GPIOC 0x4002 0800 + 0x00 */
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814)  /* GPIOC 0x4002 0800 + 0x14 */
#define GPIOC_BSRR  (*(volatile uint32_t *)0x40020818)  /* GPIOC 0x4002 0800 + 0x18 */

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

/* LED on PC13, active low (Blackpill schematic) */
static void led_init(void)
{
    RCC_AHB1ENR |= (1U << 2);       // GPIOCEN = 1: clock on
    GPIOC_MODER &= ~(0x3U << 26);   // MODER13: clear the field
    GPIOC_MODER |= (0x1U << 26);    // MODER13 = 01: output
}

static void led_toggle(void)
{
    GPIOC_ODR ^= (1U << 13);        // ODR13: PC13 high or low
}

static void led_on(void)
{
    GPIOC_BSRR = (1U << (13 + 16)); // BR13: PC13 low, LED on
}

static void led_off(void)
{
    GPIOC_BSRR = (1U << 13);        // BS13: PC13 high, LED off
}

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void hard_fault_handler(void)
{
    // fast blink (something went wrong)
    while(1)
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
        if(step % 2 == 0)
        {
            led_off();
        }else
        {
            led_on();
        }
        delay(pattern[step] * unit);
        step = (step + 1) % sizeof(pattern);
    }
}
