#include "driver_gpio.h"
#include <stdint.h>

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

// the CPU jumps here on every SysTick interrupt (vector table, 0x3C)
void SysTick_Handler(void)
{
    static uint32_t count = 0;      // keeps its value between calls

    count++;
    if(count == 500)                // 500 ticks of 1 ms
    {
        count = 0;
        gpio_toggle(pins[PIN_LED].pin);
    }
}

int main(void)
{
    gpio_init_table(pins, sizeof(pins) / sizeof(pins[0]));

    SysTick->LOAD = 16000 - 1;                  // 16 MHz / 16000 = one tick per ms
    SysTick->VAL = 0;                           // start counting from LOAD
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk  // processor clock
                  | SysTick_CTRL_TICKINT_Msk    // interrupt at zero
                  | SysTick_CTRL_ENABLE_Msk;    // start

    while(1)
    {
    }
}
