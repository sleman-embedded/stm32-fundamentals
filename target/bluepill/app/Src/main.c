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
    [PIN_LED]     = {.pin = {GPIOC, GPIO_PIN_13}, .mode = GPIO_MODE_OUTPUT_2MHZ,
                     .init_state = GPIO_STATE_HIGH},     /* high: LED off */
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

    systick_timeout_t step_timeout;
    systick_timeout_start(&step_timeout, pattern[step] * unit_ms);

    while(1)
    {
        /* task 1: move the pattern one step when its time is over */
        if(systick_timeout_expired(&step_timeout))
        {
            step = (step + 1) % sizeof(pattern);
            systick_timeout_start(&step_timeout, pattern[step] * unit_ms);
        }

        /* task 2: the LED follows the pattern (no user button on this board) */
        if(step % 2 == 1)
        {
            gpio_clear(pins[PIN_LED].pin);     /* low: LED on */
        }
        else
        {
            gpio_set(pins[PIN_LED].pin);       /* high: LED off */
        }
    }
}
