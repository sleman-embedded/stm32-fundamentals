#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014)
#define GPIOA_BSRR  (*(volatile uint32_t *)0x40020018)

#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)
#define GPIOC_IDR   (*(volatile uint32_t *)0x40020810)

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

/* LED LD2 on PA5, active high (Nucleo schematic) */
static void led_init(void)
{
    RCC_AHB1ENR |= (1U << 0);       // GPIOAEN = 1: clock on
    GPIOA_MODER &= ~(0x3U << 10);   // MODER5: clear the field
    GPIOA_MODER |= (0x1U << 10);    // MODER5 = 01: output
}

static void led_toggle(void)
{
    GPIOA_ODR ^= (1U << 5);         // ODR5: PA5 high or low
}

static void led_on(void)
{
    GPIOA_BSRR = (1U << 5);         // BS5: PA5 high, LED on
}

static void led_off(void)
{
    GPIOA_BSRR = (1U << (5 + 16));  // BR5: PA5 low, LED off
}

// B1 on PC13, to GND when pressed, external pull-up (Nucleo schematic)
static void button_init(void)
{
    RCC_AHB1ENR |= (1U << 2);       // GPIOCEN = 1: clock on
    GPIOC_MODER &= ~(0x3U << 26);   // MODER13 = 00: input
}

static int button_pressed(void)
{
    return (GPIOC_IDR & (1U << 13)) == 0;   // IDR13 = 0: pressed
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
    button_init();

    while(1)
    {
        if(step % 2 == 0)
        {
            led_on();
        }
        else
        {
            led_off();
        }

        uint32_t length = pattern[step] * unit;
        if(button_pressed())
        {
            length = length / 4;    // B1 held: 4 times faster
        }
        delay(length);

        step = (step + 1) % sizeof(pattern);
    }
}
