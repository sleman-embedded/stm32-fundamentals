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

void gpio_set_mode(gpio_pin_t pin, gpio_mode_e mode)
{
    pin.port->MODER &= ~(0x3U << (pin.number * 2));
    pin.port->MODER |= ((uint32_t)mode << (pin.number * 2));
}
