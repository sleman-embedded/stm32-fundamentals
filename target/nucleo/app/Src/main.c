#include "driver_gpio.h"
#include <stdint.h>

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
