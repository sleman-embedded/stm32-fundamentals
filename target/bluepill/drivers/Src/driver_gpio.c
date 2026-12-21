#include "driver_gpio.h"

static const gpio_pin_t led = {GPIOC, GPIO_PIN_13}; /* active low (bluepill schematic) */

/* private: only this file can call it */
static void gpio_clock_enable(GPIO_TypeDef *port)
{
    if(port == GPIOA)
    {
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    }else if(port == GPIOB)
    {
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    }else if(port == GPIOC)
    {
        RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    }else if(port == GPIOD)
    {
        RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
    }else if(port == GPIOE)
    {
        RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;
    }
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

void led_toggle(void)
{
    led.port->ODR ^= (1U << led.number);               /* high or low */
}

void led_on(void)
{
    led.port->BSRR = (1U << (led.number + 16));        /* reset bit: low, LED on */
}

void led_off(void)
{
    led.port->BSRR = (1U << led.number);               /* set bit: high, LED off */
}
