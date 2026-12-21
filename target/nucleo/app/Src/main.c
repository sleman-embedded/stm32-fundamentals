#include "driver_gpio.h"
#include <stdint.h>


const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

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
        led_toggle();
        delay(50000);
    }
}

int main(void)
{
    led_init();
    button_init();

    while(1)
    {
        if(step % 2 == 0)
        {
            led_on();
        }
        else
        {
            led_off();
        }

        uint32_t length = pattern[step] * unit;
        if(button_pressed())
        {
            length = length / 4;    // B1 held: 4 times faster
        }
        delay(length);

        step = (step + 1) % sizeof(pattern);
    }
}
