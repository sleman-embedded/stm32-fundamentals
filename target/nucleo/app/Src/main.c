#include <stdint.h>
#include "regs.h"


const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

/* LED LD2 on PA5, active high (Nucleo schematic) */
static void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;        // clock on
    GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;     // MODER5: clear the field
    GPIOA->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << GPIO_MODER_MODER5_Pos);  // MODER5 = 01: output
}

static void led_toggle(void)
{
    GPIOA->ODR ^= GPIO_ODR_OD5;                 // PA5 high or low
}

static void led_on(void)
{
    GPIOA->BSRR = GPIO_BSRR_BS5;                // PA5 high, LED on
}

static void led_off(void)
{
    GPIOA->BSRR = GPIO_BSRR_BR5;                // PA5 low, LED off
}

// B1 on PC13, to GND when pressed, external pull-up (Nucleo schematic)
static void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;        // clock on
    GPIOC->MODER &= ~GPIO_MODER_MODER13_Msk;    // MODER13 = 00: input
}

static int button_pressed(void)
{
    return (GPIOC->IDR & GPIO_IDR_ID13) == 0;   // IDR13 = 0: pressed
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
