#include "driver_gpio.h"

static const gpio_pin_t led = {GPIOA, GPIO_PIN_5};  // active high (nucleo schematic)
static const gpio_pin_t key = {GPIOC, GPIO_PIN_13}; // to GND when pressed, external pull-up

/* LED LD2 on PA5, active high (Nucleo schematic) */
void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;        // clock on
    led.port->MODER &= ~(0x3U << (led.number * 2));    // 2 bits per pin: clear
    led.port->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << (led.number * 2));
}

void led_toggle(void)
{
    led.port->ODR ^= (1U << led.number);               // high or low
}

void led_on(void)
{
    led.port->BSRR = (1U << led.number);               // set bit: high, LED on
}

void led_off(void)
{
    led.port->BSRR = (1U << (led.number + 16));        // reset bit: low, LED off
}

// B1 on PC13, to GND when pressed, external pull-up (Nucleo schematic)
void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;        // clock on
    key.port->MODER &= ~(0x3U << (key.number * 2));    // 00: input
}

int button_pressed(void)
{
    return (key.port->IDR & (1U << key.number)) == 0;    // 0: pressed
}
