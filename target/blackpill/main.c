#include <stdint.h>

// addresses from the reference manual (RM0383): base + offset
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)  /* RCC   0x4002 3800 + 0x30 */
#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)  /* GPIOC 0x4002 0800 + 0x00 */
#define GPIOC_ODR   (*(volatile uint32_t *)0x40020814)  /* GPIOC 0x4002 0800 + 0x14 */
#define GPIOC_BSRR  (*(volatile uint32_t *)0x40020818)  /* GPIOC 0x4002 0800 + 0x18 */

#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)  /* GPIOA 0x4002 0000 + 0x00 */
#define GPIOA_PUPDR (*(volatile uint32_t *)0x4002000C)  /* GPIOA 0x4002 0000 + 0x0C */
#define GPIOA_IDR   (*(volatile uint32_t *)0x40020010)  /* GPIOA 0x4002 0000 + 0x10 */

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

// KEY on PA0, to GND when pressed (Blackpill schematic)
static void button_init(void)
{
    RCC_AHB1ENR |= (1U << 0);          // GPIOAEN = 1: clock on
    GPIOA_MODER &= ~(0x3U << 0);       // MODER0 = 00: input
    GPIOA_PUPDR &= ~(0x3U << 0);       // PUPDR0: clear the field
    GPIOA_PUPDR |= (0x1U << 0);        // PUPDR0 = 01: pull-up
}

static int button_pressed(void)
{
    return (GPIOA_IDR & (1U << 0)) == 0;    // IDR = 0: pressed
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
    button_init();

    while(1)
    {
        if(step % 2 == 0)
        {
            led_off();
        }else
        {
            led_on();
        }

        uint32_t length = pattern[step]*unit;
        if(button_pressed())
        {
            length = length / 4;    // KEY held: 4 times faster
        }
        delay(length);

        step = (step + 1) % sizeof(pattern);
    }
}
