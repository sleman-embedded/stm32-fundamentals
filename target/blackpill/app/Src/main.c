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
    [PIN_LED]       = {.pin = {GPIOC, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT},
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

    while(1)
    {
        if(step % 2 == 0)
        {
            gpio_set(pins[PIN_LED].pin);                        // high: LED off
        }else
        {
            gpio_clear(pins[PIN_LED].pin);                      // low: LED on
        }

        uint32_t length = pattern[step] * unit_ms;
        if(gpio_read(pins[PIN_KEY].pin) == GPIO_STATE_LOW)
        {
            length = length / 4;                                // KEY held: 4 times faster
        }
        systick_delay_ms(length);
        step = (step + 1) % sizeof(pattern);
    }
}
