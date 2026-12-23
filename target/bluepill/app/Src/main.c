#include "driver_gpio.h"
#include "driver_systick.h"
#include <stdint.h>

const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit_ms = 150;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

/* the pins of this board, by name */
enum
{
    PIN_LED,            /* PC13, active low (Bluepill schematic) */
    PIN_UART_TX         /* PA9 = USART1_TX (datasheet), used in course 2 */
};

/* cnf left out is zero: push-pull output */
static const gpio_config_t pins[] = {
    [PIN_LED]     = {.pin = {GPIOC, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT_2MHZ},
    [PIN_UART_TX] = {.pin = {GPIOA, GPIO_PIN_9},  .mode = GPIO_MODE_OUTPUT_2MHZ, .cnf = GPIO_CNF_OUT_AF_PP},
};

/* busy loop: in a fault the SysTick interrupt can't run */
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
        gpio_toggle(pins[PIN_LED].pin);
        delay(25000);
    }
}

int main(void)
{
    gpio_init_table(pins, sizeof(pins) / sizeof(pins[0]));
    systick_init(8000000);                      /* HSI, 8 MHz */

    while(1)
    {
        if(step % 2 == 0)
        {
            gpio_set(pins[PIN_LED].pin);       /* high: LED off */
        }
        else
        {
            gpio_clear(pins[PIN_LED].pin);     /* low: LED on */
        }
        systick_delay_ms(pattern[step] * unit_ms);
        step = (step + 1) % sizeof(pattern);
    }
}
