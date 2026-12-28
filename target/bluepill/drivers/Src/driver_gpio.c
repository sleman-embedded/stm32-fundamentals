#include "driver_gpio.h"

/* private: the clock bit of a port (RM0008 Table 3 and 7.3.7) */
static uint32_t gpio_clock_bit(GPIO_TypeDef *port)
{
    uint32_t index = ((uint32_t)port - GPIOA_BASE) / 0x400U;    /* A: 0, B: 1, ... E: 4 */

    return 1U << (index + 2);           /* port A is bit 2: bit 0 is AFIO, bit 1 is reserved */
}

void gpio_clock_enable(GPIO_TypeDef *port)
{
    RCC->APB2ENR |= gpio_clock_bit(port);
}

void gpio_clock_disable(GPIO_TypeDef *port)
{
    RCC->APB2ENR &= ~gpio_clock_bit(port);
}
