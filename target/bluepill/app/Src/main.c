#include "driver_gpio.h"
#include <stdint.h>


const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit = 100000;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

/* pin, mode, output config */
static const gpio_config_t led_config = {
    {GPIOC, GPIO_PIN_13}, GPIO_MODE_OUTPUT_2MHZ, GPIO_CNF_OUT_PP
};

/* PA9 = USART1_TX (datasheet), used in course 2: no AF number, the F103 has no AFR */
static const gpio_config_t uart_tx_config = {
    {GPIOA, GPIO_PIN_9}, GPIO_MODE_OUTPUT_2MHZ, GPIO_CNF_OUT_AF_PP
};

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void HardFault_Handler(void)
{
    while(1)                    /* fast blink: something went wrong */
    {
        gpio_toggle(led_config.pin);
        delay(25000);
    }
}

int main(void)
{
    gpio_init(&led_config);
    gpio_init(&uart_tx_config);

    while(1)
    {
        if(step % 2 == 0)
        {
            gpio_set(led_config.pin);       /* high: LED off */
        }
        else
        {
            gpio_clear(led_config.pin);     /* low: LED on */
        }
        delay(pattern[step] * unit);
        step = (step + 1) % sizeof(pattern);
    }
}
