#ifndef DRIVER_SYSTICK_H
#define DRIVER_SYSTICK_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f1xx.h"

/* a timeout: when it started and how long it lasts */
typedef struct
{
    uint32_t start_ms;
    uint32_t duration_ms;
} systick_timeout_t;

/** @brief Start the SysTick with one interrupt per ms. core_clock_hz: 8000000 (HSI). */
void systick_init(uint32_t core_clock_hz);

/** @brief Stop the SysTick and its interrupt. */
void systick_deinit(void);

/** @brief Milliseconds since systick_init. */
uint32_t systick_get_ms(void);

/** @brief Wait at least ms milliseconds (blocking). */
void systick_delay_ms(uint32_t ms);

/** @brief Start (or restart) a timeout of duration_ms from now. */
void systick_timeout_start(systick_timeout_t *timeout, uint32_t duration_ms);

/** @brief true if the timeout is over. Returns at once (non-blocking). */
bool systick_timeout_expired(const systick_timeout_t *timeout);

#endif
