#include "driver_gpio.h"

static const gpio_pin_t led = {GPIOA, GPIO_PIN_5};  // active high (nucleo schematic)
static const gpio_pin_t key = {GPIOC, GPIO_PIN_13}; // to GND when pressed, external pull-up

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

int button_pressed(void)
{
    return (key.port->IDR & (1U << key.number)) == 0;    // 0: pressed
}
