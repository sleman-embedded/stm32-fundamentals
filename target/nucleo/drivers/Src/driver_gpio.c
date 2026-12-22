#include "driver_gpio.h"

// private: only this file can call it
static void gpio_clock_enable(GPIO_TypeDef *port)
{
    if(port == GPIOA)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    }else if(port == GPIOB)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    }else if(port == GPIOC)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    }else if(port == GPIOD)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    }else if(port == GPIOE)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
    }else if(port == GPIOH)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
    }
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

    port->MODER &= ~(0x3U << (n * 2));           // mode last
    port->MODER |= ((uint32_t)config->mode << (n * 2));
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
