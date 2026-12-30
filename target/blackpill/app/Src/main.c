#include "driver_gpio.h"
#include "driver_systick.h"
#include <stdint.h>

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit_ms = 150;                     // length of one step
uint32_t step;                              // where we are in the pattern

// the pins of this board, by name
enum
{
    PIN_LED,            // PC13, active low (Blackpill schematic)
    PIN_KEY,            // PA0, to GND when pressed
    PIN_UART_TX         // PA9 = USART1_TX (AF7, datasheet Table 9), used in course 2
};

static const gpio_config_t pins[] = {
    [PIN_LED]       = {.pin = {GPIOC, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT,
                       .init_state = GPIO_STATE_HIGH},
    [PIN_KEY]       = {.pin = {GPIOA, GPIO_PIN_0},  .mode = GPIO_MODE_INPUT, .pull = GPIO_PULL_UP},
    [PIN_UART_TX]   = {.pin = {GPIOA, GPIO_PIN_9},  .mode = GPIO_MODE_ALTFN, .af = GPIO_AF7},
};


// busy loop: in a fault the SysTick interrupt can't run
static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void HardFault_Handler(void)
{
    // fast blink (something went wrong)
    while(1)
    {
        gpio_toggle(pins[PIN_LED].pin);
        delay(50000);
    }
}


int main(void)
{
    gpio_init_table(pins, sizeof(pins) / sizeof(pins[0]));
    systick_init(16000000);         // HSI, 16 MHz

    systick_timeout_t step_timeout;
    systick_timeout_start(&step_timeout, pattern[step] * unit_ms);

    while(1)
    {
        //task 1: move the pattern one step when its time is over
        if(systick_timeout_expired(&step_timeout))
        {
            step = (step + 1) % sizeof(pattern);
            systick_timeout_start(&step_timeout, pattern[step] * unit_ms);
        }

        // task 2: KEY held turns the LED on, at once
        if(gpio_read(pins[PIN_KEY].pin) == GPIO_STATE_LOW || step % 2 == 1)
        {
            gpio_clear(pins[PIN_LED].pin);                      // low: LED on
        }else
        {
            gpio_set(pins[PIN_LED].pin);                        // high: LED off
        }
    }
}
