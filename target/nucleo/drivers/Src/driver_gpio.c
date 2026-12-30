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

void gpio_write(gpio_pin_t pin, gpio_state_e state)
{
    if(state == GPIO_STATE_HIGH)
    {
        pin.port->BSRR = (1U << pin.number);            // set bit: high
    }else
    {
        pin.port->BSRR = (1U << (pin.number + 16));     // reset bit: low
    }
}

void gpio_init(const gpio_config_t *config)
{
    gpio_clock_enable(config->pin.port);

    gpio_write(config->pin, config->init_state);    // before the pin is an output
    gpio_set_otype(config->pin, config->otype);
    gpio_set_speed(config->pin, config->speed);
    gpio_set_pull(config->pin, config->pull);
    gpio_set_af(config->pin, config->af);
    gpio_set_mode(config->pin, config->mode);       // last: now the pin is ready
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
    if(pin.port->ODR & (1U << pin.number))              // high now?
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
    gpio_set_mode(pin, GPIO_MODE_INPUT);            // first: the pin stops driving
    gpio_set_otype(pin, GPIO_OTYPE_PP);
    gpio_set_speed(pin, GPIO_SPEED_LOW);
    gpio_set_pull(pin, GPIO_PULL_NONE);
    gpio_set_af(pin, GPIO_AF0);
    gpio_write(pin, GPIO_STATE_LOW);
}

void gpio_init_table(const gpio_config_t *table, uint32_t count)
{
    for(uint32_t i = 0; i < count; i++)
    {
        gpio_init(&table[i]);
    }
}
