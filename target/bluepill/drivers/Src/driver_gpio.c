#include "driver_gpio.h"

/* private: the enable bit of a port (RM0008, RCC_APB2ENR) */
static uint32_t gpio_clock_bit(GPIO_TypeDef *port)
{
    if(port == GPIOA)
    {
        return RCC_APB2ENR_IOPAEN;
    }else if(port == GPIOB)
    {
        return RCC_APB2ENR_IOPBEN;
    }else if(port == GPIOC)
    {
        return RCC_APB2ENR_IOPCEN;
    }else if(port == GPIOD)
    {
        return RCC_APB2ENR_IOPDEN;
    }else if(port == GPIOE)
    {
        return RCC_APB2ENR_IOPEEN;
    }
    return 0;
}

void gpio_clock_enable(GPIO_TypeDef *port)
{
    RCC->APB2ENR |= gpio_clock_bit(port);
}

void gpio_clock_disable(GPIO_TypeDef *port)
{
    RCC->APB2ENR &= ~gpio_clock_bit(port);
}

/* all registers of the port back to their reset values (RM0008, RCC_APB2RSTR) */
void gpio_port_reset(GPIO_TypeDef *port)
{
    uint32_t bit = gpio_clock_bit(port);    /* same position in APB2RSTR */

    RCC->APB2RSTR |= bit;                   /* hold the port in reset */
    RCC->APB2RSTR &= ~bit;                  /* release it */
}

void gpio_init(const gpio_config_t *config)
{
    GPIO_TypeDef *port = config->pin.port;
    uint32_t n = config->pin.number;

    gpio_clock_enable(port);

    /* pins 0 to 7 in CRL, 8 to 15 in CRH: 4 bits per pin, MODE then CNF */
    volatile uint32_t *cr = (n < 8) ? &port->CRL : &port->CRH;
    uint32_t shift = (n % 8) * 4;

    *cr &= ~(0xFU << shift);
    *cr |= (((uint32_t)config->cnf << 2) | (uint32_t)config->mode) << shift;
}

void gpio_init_table(const gpio_config_t *table, uint32_t count)
{
    for(uint32_t i = 0; i < count; i++)
    {
        gpio_init(&table[i]);
    }
}

void gpio_set(gpio_pin_t pin)
{
    pin.port->BSRR = (1U << pin.number);                /* set bit: high */
}

void gpio_clear(gpio_pin_t pin)
{
    pin.port->BSRR = (1U << (pin.number + 16));         /* reset bit: low */
}

void gpio_write(gpio_pin_t pin, gpio_state_e state)
{
    if(state == GPIO_STATE_HIGH)
    {
        gpio_set(pin);
    }else
    {
        gpio_clear(pin);
    }
}

void gpio_toggle(gpio_pin_t pin)
{
    if(pin.port->ODR & (1U << pin.number))              /* high now? */
    {
        gpio_clear(pin);
    }else
    {
        gpio_set(pin);
    }
}

gpio_state_e gpio_read(gpio_pin_t pin)
{
    if(pin.port->IDR & (1U << pin.number))
    {
        return GPIO_STATE_HIGH;
    }
    return GPIO_STATE_LOW;
}

gpio_mode_e gpio_get_mode(gpio_pin_t pin)
{
    /* pins 0 to 7 in CRL, 8 to 15 in CRH: MODE is the low 2 bits of the 4 */
    uint32_t cr = (pin.number < 8) ? pin.port->CRL : pin.port->CRH;

    return (gpio_mode_e)((cr >> ((pin.number % 8) * 4)) & 0x3U);
}
