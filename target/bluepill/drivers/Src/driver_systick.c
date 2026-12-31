#include "driver_systick.h"

static volatile uint32_t ticks_ms = 0;          /* changed by the interrupt */

void systick_init(uint32_t core_clock_hz)
{
    ticks_ms = 0;

    SysTick->LOAD = (core_clock_hz / 1000U) - 1U;   /* one tick per ms */
    SysTick->VAL = 0;                               /* start counting from LOAD */
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk      /* processor clock */
                  | SysTick_CTRL_TICKINT_Msk        /* interrupt at zero */
                  | SysTick_CTRL_ENABLE_Msk;        /* start */
}

void systick_deinit(void)
{
    SysTick->CTRL = 0;      /* no interrupt, no counting */
    SysTick->VAL = 0;
}

uint32_t systick_get_ms(void)
{
    return ticks_ms;
}

void systick_delay_ms(uint32_t ms)
{
    uint32_t start = systick_get_ms();

    while((systick_get_ms() - start) <= ms) /* <= : at least ms full ms */
    {
    }
}

void systick_timeout_start(systick_timeout_t *timeout, uint32_t duration_ms)
{
    timeout->start_ms = systick_get_ms();
    timeout->duration_ms = duration_ms;
}

bool systick_timeout_expired(const systick_timeout_t *timeout)
{
    /* >, not >=: the first ms can be short, so wait one tick more */
    return (systick_get_ms() - timeout->start_ms) > timeout->duration_ms;
}

/* the CPU jumps here on every SysTick interrupt (vector table, 0x3C) */
void SysTick_Handler(void)
{
    ticks_ms++;
}
