#include <stdint.h>
#include "regs.h"


const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit = 100000;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

/* LED on PC13, active low (Bluepill schematic) */
static void led_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;                         /* clock on */
    GPIOC->CRH &= ~(GPIO_CRH_CNF13_Msk | GPIO_CRH_MODE13_Msk);  /* CNF13, MODE13: clear the field */
    GPIOC->CRH |= ((uint32_t)GPIO_MODE_OUTPUT_2MHZ << GPIO_CRH_MODE13_Pos);    /* CNF13 = 00, MODE13 = 10: output 2 MHz */
}

static void led_toggle(void)
{
    GPIOC->ODR ^= GPIO_ODR_ODR13;               /* PC13 high or low */
}

static void led_on(void)
{
    GPIOC->BSRR = GPIO_BSRR_BR13;               /* PC13 low, LED on */
}

static void led_off(void)
{
    GPIOC->BSRR = GPIO_BSRR_BS13;               /* PC13 high, LED off */
}

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void hard_fault_handler(void)
{
    while(1)                    /* fast blink: something went wrong */
    {
        led_toggle();
        delay(25000);
    }
}

int main(void)
{
    led_init();

    while(1)
    {
        if(step % 2 == 0)
        {
            led_off();
        }
        else
        {
            led_on();
        }
        delay(pattern[step] * unit);
        step = (step + 1) % sizeof(pattern);
    }
}
