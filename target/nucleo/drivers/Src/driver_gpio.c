#include "driver_gpio.h"

// private: the enable bit of a port (RM0368, RCC_AHB1ENR)
static uint32_t gpio_clock_bit(GPIO_TypeDef *port)
{
    if(port == GPIOA)
    {
        return RCC_AHB1ENR_GPIOAEN;
    }else if(port == GPIOB)
    {
        return RCC_AHB1ENR_GPIOBEN;
    }else if(port == GPIOC)
    {
        return RCC_AHB1ENR_GPIOCEN;
    }else if(port == GPIOD)
    {
        return RCC_AHB1ENR_GPIODEN;
    }else if(port == GPIOE)
    {
        return RCC_AHB1ENR_GPIOEEN;
    }else if(port == GPIOH)
    {
        return RCC_AHB1ENR_GPIOHEN;
    }
    return 0;
}

void gpio_clock_enable(GPIO_TypeDef *port)
{
    RCC->AHB1ENR |= gpio_clock_bit(port);
}

void gpio_clock_disable(GPIO_TypeDef *port)
{
    RCC->AHB1ENR &= ~gpio_clock_bit(port);
}

// all registers of the port back to their reset values (RM0368, RCC_AHB1RSTR)
void gpio_port_reset(GPIO_TypeDef *port)
{
    uint32_t bit = gpio_clock_bit(port);    // same position in AHB1RSTR

    RCC->AHB1RSTR |= bit;                   // hold the port in reset
    RCC->AHB1RSTR &= ~bit;                  // release it
}

void gpio_init(const gpio_config_t *config)
{
    GPIO_TypeDef *port = config->pin.port;
    uint32_t n = config->pin.number;

    gpio_clock_enable(port);

    port->OTYPER &= ~(0x1U << n);           // 1 bit per pin
    port->OTYPER |= ((uint32_t)config->otype << n);

    port->OSPEEDR &= ~(0x3U << (n * 2));    // 2 bits per pin
    port->OSPEEDR |= ((uint32_t)config->speed << (n * 2));

    port->PUPDR &= ~(0x3U << (n * 2));
    port->PUPDR |= ((uint32_t)config->pull << (n * 2));

    uint32_t reg = n / 8;                   // AFR[0]: pins 0..7, AFR[1]: 8..15
    uint32_t pos = (n % 8) * 4;             // 4 bits per pin
    port->AFR[reg] &= ~(0xFU << pos);
    port->AFR[reg] |= ((uint32_t)config->af << pos);

    port->MODER &= ~(0x3U << (n * 2));           // mode last
    port->MODER |= ((uint32_t)config->mode << (n * 2));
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
    pin.port->BSRR = (1U << pin.number);                // set bit: high
}

void gpio_clear(gpio_pin_t pin)
{
    pin.port->BSRR = (1U << (pin.number + 16));         // reset bit: low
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

gpio_mode_e gpio_get_mode(gpio_pin_t pin)
{
    return (gpio_mode_e)((pin.port->MODER >> (pin.number * 2)) & 0x3U);
}
