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

/* private: write one field of a register, the other bits stay */
static void gpio_write_field(volatile uint32_t *reg, uint32_t pos, uint32_t mask, uint32_t value)
{
    *reg &= ~(mask << pos);     /* clear the field */
    *reg |= (value << pos);     /* set the new value */
}

/* private: the register of a pin. CRL: pins 0..7, CRH: pins 8..15 */
static volatile uint32_t *gpio_cr(gpio_pin_t pin)
{
    return (pin.number < 8) ? &pin.port->CRL : &pin.port->CRH;
}

/* 4 bits per pin: MODE is the low 2, CNF the high 2 */
void gpio_set_mode(gpio_pin_t pin, gpio_mode_e mode)
{
    gpio_write_field(gpio_cr(pin), (pin.number % 8) * 4, 0x3U, mode);
}

void gpio_set_cnf(gpio_pin_t pin, gpio_cnf_out_e cnf)
{
    gpio_write_field(gpio_cr(pin), (pin.number % 8) * 4 + 2, 0x3U, cnf);
}

void gpio_write(gpio_pin_t pin, gpio_state_e state)
{
    if(state == GPIO_STATE_HIGH)
    {
        pin.port->BSRR = (1U << pin.number);            /* set bit: high */
    }else
    {
        pin.port->BSRR = (1U << (pin.number + 16));     /* reset bit: low */
    }
}

void gpio_init(const gpio_config_t *config)
{
    gpio_clock_enable(config->pin.port);

    gpio_write(config->pin, config->init_state);    /* before the pin is an output */
    gpio_set_cnf(config->pin, config->cnf);
    gpio_set_mode(config->pin, config->mode);       /* last: now the pin is ready */
}

void gpio_set(gpio_pin_t pin)
{
    gpio_write(pin, GPIO_STATE_HIGH);
}

void gpio_clear(gpio_pin_t pin)
{
    gpio_write(pin, GPIO_STATE_LOW);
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

void gpio_deinit(gpio_pin_t pin)
{
    gpio_set_mode(pin, GPIO_MODE_INPUT);            /* first: the pin stops driving */
    gpio_set_cnf(pin, GPIO_CNF_OUT_OD);             /* 01: in input mode, floating (reset value) */
    gpio_write(pin, GPIO_STATE_LOW);
}

void gpio_init_table(const gpio_config_t *table, uint32_t count)
{
    for(uint32_t i = 0; i < count; i++)
    {
        gpio_init(&table[i]);
    }
}
