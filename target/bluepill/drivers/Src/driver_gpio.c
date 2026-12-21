#include "driver_gpio.h"

static const gpio_pin_t led = {GPIOC, GPIO_PIN_13}; /* active low (bluepill schematic) */

/* LED on PC13, active low (Bluepill schematic) */
void led_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;                         /* clock on */
    /* pins 8 to 15 are in CRH, 4 bits per pin: MODE (2 bits), then CNF (2 bits) */
    led.port->CRH &= ~(0xFU << ((led.number - 8) * 4));       /* clear: CNF = 00, push-pull */
    led.port->CRH |= ((uint32_t)GPIO_MODE_OUTPUT_2MHZ << ((led.number - 8) * 4));  /* MODE = 10: output 2 MHz */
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
