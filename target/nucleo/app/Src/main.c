#include "driver_gpio.h"
#include "driver_systick.h"
#include <stdint.h>

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit_ms = 150;                     // length of one step
uint32_t step;                              // where we are in the pattern

// the pins of this board, by name
enum
{
    PIN_LED,            // PA5 = LD2, active high (Nucleo schematic)
    PIN_KEY,            // PC13 = B1, to GND when pressed, external pull-up
    PIN_UART_TX         // PA9 = USART1_TX (AF7, datasheet), used in course 2
};

// fields left out are zero: push-pull, low speed, no pull, AF0
static const gpio_config_t pins[] = {
    [PIN_LED]     = {.pin = {GPIOA, GPIO_PIN_5},  .mode = GPIO_MODE_OUTPUT},
    [PIN_KEY]     = {.pin = {GPIOC, GPIO_PIN_13}, .mode = GPIO_MODE_INPUT},
    [PIN_UART_TX] = {.pin = {GPIOA, GPIO_PIN_9},  .mode = GPIO_MODE_ALTFN, .af = GPIO_AF7},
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
    while(1)                    // fast blink: something went wrong
    {
        gpio_toggle(pins[PIN_LED].pin);
        delay(50000);
    }
}

int main(void)
{
    gpio_init_table(pins, sizeof(pins) / sizeof(pins[0]));
    systick_init(16000000);                     // HSI, 16 MHz

    while(1)
    {
        if(step % 2 == 0)
        {
            gpio_set(pins[PIN_LED].pin);       // high: LED on
        }
        else
        {
            gpio_clear(pins[PIN_LED].pin);     // low: LED off
        }

        uint32_t length = pattern[step] * unit_ms;
        if(gpio_read(pins[PIN_KEY].pin) == GPIO_STATE_LOW)
        {
            length = length / 4;    // B1 held: 4 times faster
        }
        systick_delay_ms(length);

        step = (step + 1) % sizeof(pattern);
    }
}
