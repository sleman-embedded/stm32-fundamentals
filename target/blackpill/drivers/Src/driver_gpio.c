#include "driver_gpio.h"

static const gpio_pin_t led = {GPIOC, GPIO_PIN_13}; // active low (blackpill schematic)
static const gpio_pin_t key = {GPIOA, GPIO_PIN_0};  // to GND when pressed

/* LED on PC13, active low (Blackpill schematic) */
void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;            // clock on
    led.port->MODER &= ~(0x3U << (led.number * 2));    // 2 bits per pin: clear
    led.port->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << (led.number * 2));
}

void led_toggle(void)
{
    led.port->ODR ^= (1U << led.number);               // high or low
}

void led_on(void)
{
    led.port->BSRR = (1U << (led.number + 16));        // reset bit: low, LED on
}

void led_off(void)
{
    led.port->BSRR = (1U << led.number);               // set bit: high, LED off
}

// KEY on PA0, to GND when pressed (Blackpill schematic)
void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;            // clock on
    key.port->MODER &= ~(0x3U << (key.number * 2));    // 00: input
    key.port->PUPDR &= ~(0x3U << (key.number * 2));    
    key.port->PUPDR |= ((uint32_t)GPIO_PULL_UP << (key.number * 2));
}

int button_pressed(void)
{
    return (key.port->IDR & (1U << key.number)) == 0;    // 0: pressed
}

