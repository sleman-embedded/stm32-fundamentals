#include <stdint.h>

/* address from the reference manual (RM0008): base + offset */
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018)  /* RCC   0x4002 1000 + 0x18 */

/* GPIO register map of the F103 (RM0008 9.5): not the same as the F4 */
typedef struct
{
    volatile uint32_t CRL;          /* 0x00 */
    volatile uint32_t CRH;          /* 0x04 */
    volatile uint32_t IDR;          /* 0x08 */
    volatile uint32_t ODR;          /* 0x0C */
    volatile uint32_t BSRR;         /* 0x10 */
    volatile uint32_t BRR;          /* 0x14 */
    volatile uint32_t LCKR;         /* 0x18 */
} gpio_regs_t;

#define GPIOC ((gpio_regs_t *)0x40011000)  /* base of port C (RM0008 Table 3) */

const uint8_t pattern[] = {6, 1, 1, 1};     /* blink pattern in steps */
uint32_t unit = 100000;                     /* length of one step */
uint32_t step;                              /* where we are in the pattern */

/* LED on PC13, active low (Bluepill schematic) */
static void led_init(void)
{
    RCC_APB2ENR |= (1U << 4);       /* IOPCEN = 1: clock on */
    GPIOC->CRH &= ~(0xFU << 20);     /* CNF13, MODE13: clear the field */
    GPIOC->CRH |= (0x2U << 20);      /* CNF13 = 00, MODE13 = 10: output 2 MHz */
}

static void led_toggle(void)
{
    GPIOC->ODR ^= (1U << 13);        /* ODR13: PC13 high or low */
}

static void led_on(void)
{
    GPIOC->BSRR = (1U << (13 + 16)); /* BR13: PC13 low, LED on */
}

static void led_off(void)
{
    GPIOC->BSRR = (1U << 13);        /* BS13: PC13 high, LED off */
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
