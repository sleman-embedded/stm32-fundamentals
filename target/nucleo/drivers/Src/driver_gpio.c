#include "driver_gpio.h"
#include "regs.h"

/* LED LD2 on PA5, active high (Nucleo schematic) */
void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;        // clock on
    GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;     // MODER5: clear the field
    GPIOA->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << GPIO_MODER_MODER5_Pos);  // MODER5 = 01: output
}

void led_toggle(void)
{
    GPIOA->ODR ^= GPIO_ODR_OD5;                 // PA5 high or low
}

void led_on(void)
{
    GPIOA->BSRR = GPIO_BSRR_BS5;                // PA5 high, LED on
}

void led_off(void)
{
    GPIOA->BSRR = GPIO_BSRR_BR5;                // PA5 low, LED off
}

// B1 on PC13, to GND when pressed, external pull-up (Nucleo schematic)
void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;        // clock on
    GPIOC->MODER &= ~GPIO_MODER_MODER13_Msk;    // MODER13 = 00: input
}

int button_pressed(void)
{
    return (GPIOC->IDR & GPIO_IDR_ID13) == 0;   // IDR13 = 0: pressed
}
