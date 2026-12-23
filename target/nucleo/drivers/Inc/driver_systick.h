#ifndef DRIVER_SYSTICK_H
#define DRIVER_SYSTICK_H

#include <stdint.h>
#include "stm32f4xx.h"

/** @brief Start the SysTick with one interrupt per ms. core_clock_hz: 16000000 (HSI). */
void systick_init(uint32_t core_clock_hz);

/** @brief Milliseconds since systick_init. */
uint32_t systick_get_ms(void);

/** @brief Wait at least ms milliseconds (blocking). */
void systick_delay_ms(uint32_t ms);

#endif
