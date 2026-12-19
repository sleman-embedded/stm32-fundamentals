#include <stdint.h>
#include "regs.h"


const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

/* LED on PC13, active low (Blackpill schematic) */
static void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;        // clock on
    GPIOC->MODER &= ~GPIO_MODER_MODER13_Msk;    // MODER13: clear the field
    GPIOC->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << GPIO_MODER_MODER13_Pos); // MODER13 = 01: output
}

static void led_toggle(void)
{
    GPIOC->ODR ^= GPIO_ODR_OD13;        // PC13 high or low
}

static void led_on(void)
{
    GPIOC->BSRR = GPIO_BSRR_BR13;               // PC13 low, LED on
}

static void led_off(void)
{
    GPIOC->BSRR = GPIO_BSRR_BS13;               // PC13 high, LED off
}

// KEY on PA0, to GND when pressed (Blackpill schematic)
static void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;        // clock on
    GPIOA->MODER &= ~GPIO_MODER_MODER0_Msk;     // MODER0 = 00: input
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD0_Msk;      // PUPDR0: clear the field
    GPIOA->PUPDR |= ((uint32_t)GPIO_PULL_UP << GPIO_PUPDR_PUPD0_Pos);     // pull-up
}

static int button_pressed(void)
{
    return (GPIOA->IDR & GPIO_IDR_ID0) == 0;    // IDR0 = 0: pressed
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
