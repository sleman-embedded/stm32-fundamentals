#include "driver_gpio.h"
#include "regs.h"

/* LED on PC13, active low (Blackpill schematic) */
void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;        // clock on
    GPIOC->MODER &= ~GPIO_MODER_MODER13_Msk;    // MODER13: clear the field
    GPIOC->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << GPIO_MODER_MODER13_Pos); // MODER13 = 01: output
}

void led_toggle(void)
{
    GPIOC->ODR ^= GPIO_ODR_OD13;        // PC13 high or low
}

void led_on(void)
{
    GPIOC->BSRR = GPIO_BSRR_BR13;               // PC13 low, LED on
}

void led_off(void)
{
    GPIOC->BSRR = GPIO_BSRR_BS13;               // PC13 high, LED off
}

// KEY on PA0, to GND when pressed (Blackpill schematic)
void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;        // clock on
    GPIOA->MODER &= ~GPIO_MODER_MODER0_Msk;     // MODER0 = 00: input
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD0_Msk;      // PUPDR0: clear the field
    GPIOA->PUPDR |= ((uint32_t)GPIO_PULL_UP << GPIO_PUPDR_PUPD0_Pos);     // pull-up
}

int button_pressed(void)
{
    return (GPIOA->IDR & GPIO_IDR_ID0) == 0;    // IDR0 = 0: pressed
}

