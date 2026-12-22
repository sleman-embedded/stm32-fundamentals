#include "driver_gpio.h"
#include <stdint.h>


const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

// pin, mode, output type, speed, pull, alternate function
static const gpio_config_t led_config = {
    {GPIOA, GPIO_PIN_5}, GPIO_MODE_OUTPUT, GPIO_OTYPE_PP, GPIO_SPEED_LOW, GPIO_PULL_NONE, GPIO_AF0
};
static const gpio_config_t key_config = {
    {GPIOC, GPIO_PIN_13}, GPIO_MODE_INPUT, GPIO_OTYPE_PP, GPIO_SPEED_LOW, GPIO_PULL_NONE, GPIO_AF0    // external pull-up
};

// PA9 = USART1_TX (AF7, datasheet), used in course 2
static const gpio_config_t uart_tx_config = {
    {GPIOA, GPIO_PIN_9}, GPIO_MODE_ALTFN, GPIO_OTYPE_PP, GPIO_SPEED_LOW, GPIO_PULL_NONE, GPIO_AF7
};

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void HardFault_Handler(void)
{
    while(1)                    // fast blink: something went wrong
    {
        gpio_toggle(led_config.pin);
        delay(50000);
    }
}

int main(void)
{
    gpio_init(&led_config);
    gpio_init(&key_config);
    gpio_init(&uart_tx_config);

    while(1)
    {
        if(step % 2 == 0)
        {
            gpio_set(led_config.pin);       // high: LED on
        }
        else
        {
            gpio_clear(led_config.pin);     // low: LED off
        }

        uint32_t length = pattern[step] * unit;
        if(gpio_read(key_config.pin) == GPIO_STATE_LOW)
        {
            length = length / 4;    // B1 held: 4 times faster
        }
        delay(length);

        step = (step + 1) % sizeof(pattern);
    }
}
