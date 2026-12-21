#include "driver_gpio.h"
#include "regs.h"

/* LED on PC13, active low (Bluepill schematic) */
void led_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;                         /* clock on */
    GPIOC->CRH &= ~(GPIO_CRH_CNF13_Msk | GPIO_CRH_MODE13_Msk);  /* CNF13, MODE13: clear the field */
    GPIOC->CRH |= ((uint32_t)GPIO_MODE_OUTPUT_2MHZ << GPIO_CRH_MODE13_Pos);    /* CNF13 = 00, MODE13 = 10: output 2 MHz */
}

void led_toggle(void)
{
    GPIOC->ODR ^= GPIO_ODR_ODR13;               /* PC13 high or low */
}

void led_on(void)
{
    GPIOC->BSRR = GPIO_BSRR_BR13;               /* PC13 low, LED on */
}

void led_off(void)
{
    GPIOC->BSRR = GPIO_BSRR_BS13;               /* PC13 high, LED off */
}
