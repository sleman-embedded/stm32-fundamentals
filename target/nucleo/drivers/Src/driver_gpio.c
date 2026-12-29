#include "driver_gpio.h"

// private: the clock bit of a port (RM0368 Table 1 and 6.3.9)
static uint32_t gpio_clock_bit(GPIO_TypeDef *port)
{
    uint32_t index = ((uint32_t)port - GPIOA_BASE) / 0x400U;    // A: 0, B: 1, ... H: 7

    return 1U << index;
}

void gpio_clock_enable(GPIO_TypeDef *port)
{
    RCC->AHB1ENR |= gpio_clock_bit(port);
}

void gpio_clock_disable(GPIO_TypeDef *port)
{
    RCC->AHB1ENR &= ~gpio_clock_bit(port);
}

// private: write one field of a register, the other bits stay
static void gpio_write_field(volatile uint32_t *reg, uint32_t pos, uint32_t mask, uint32_t value)
{
    *reg &= ~(mask << pos);     // clear the field
    *reg |= (value << pos);     // set the new value
}

void gpio_set_mode(gpio_pin_t pin, gpio_mode_e mode)
{
    gpio_write_field(&pin.port->MODER, pin.number * 2, 0x3U, mode);
}

void gpio_set_otype(gpio_pin_t pin, gpio_otype_e otype)
{
    gpio_write_field(&pin.port->OTYPER, pin.number, 0x1U, otype);
}

void gpio_set_speed(gpio_pin_t pin, gpio_speed_e speed)
{
    gpio_write_field(&pin.port->OSPEEDR, pin.number * 2, 0x3U, speed);
}

void gpio_set_pull(gpio_pin_t pin, gpio_pull_e pull)
{
    gpio_write_field(&pin.port->PUPDR, pin.number * 2, 0x3U, pull);
}

void gpio_set_af(gpio_pin_t pin, gpio_af_e af)
{
    // AFR[0]: pins 0..7, AFR[1]: pins 8..15, 4 bits per pin
    gpio_write_field(&pin.port->AFR[pin.number / 8], (pin.number % 8) * 4, 0xFU, af);
}
