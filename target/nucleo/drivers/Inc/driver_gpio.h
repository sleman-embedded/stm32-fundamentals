#ifndef DRIVER_GPIO_H
#define DRIVER_GPIO_H

#include <stdint.h>
#include "stm32f4xx.h"

// pin number inside a port
typedef enum
{
    GPIO_PIN_0 = 0,
    GPIO_PIN_1,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_PIN_4,
    GPIO_PIN_5,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_PIN_8,
    GPIO_PIN_9,
    GPIO_PIN_10,
    GPIO_PIN_11,
    GPIO_PIN_12,
    GPIO_PIN_13,
    GPIO_PIN_14,
    GPIO_PIN_15
} gpio_pin_number_e;

// a pin is a port and a number
typedef struct
{
    GPIO_TypeDef     *port;
    gpio_pin_number_e number;
}gpio_pin_t;

// logic level of a pin
typedef enum
{
    GPIO_STATE_LOW = 0,
    GPIO_STATE_HIGH = 1
} gpio_state_e;

// values of the MODER field (RM0368 8.4.1)
typedef enum
{
    GPIO_MODE_INPUT = 0,            // 00
    GPIO_MODE_OUTPUT = 1,           // 01
    GPIO_MODE_ALTFN = 2,            // 10
    GPIO_MODE_ANALOG = 3            // 11
} gpio_mode_e;

// values of the PUPDR field (RM0368 8.4.4)
typedef enum
{
    GPIO_PULL_NONE = 0,             // 00
    GPIO_PULL_UP = 1,               // 01
    GPIO_PULL_DOWN = 2              // 10
} gpio_pull_e;

// values of the OTYPER bit (RM0368 8.4.2)
typedef enum
{
    GPIO_OTYPE_PP = 0,              // push-pull: drives high and low
    GPIO_OTYPE_OD = 1               // open-drain: drives low only
} gpio_otype_e;

// values of the OSPEEDR field (RM0368 8.4.3)
typedef enum
{
    GPIO_SPEED_LOW = 0,             // 00
    GPIO_SPEED_MEDIUM = 1,          // 01
    GPIO_SPEED_FAST = 2,            // 10
    GPIO_SPEED_HIGH = 3             // 11
} gpio_speed_e;

// alternate functions (AFRL/AFRH, RM0368 8.4.9, 8.4.10)
typedef enum
{
    GPIO_AF0 = 0,
    GPIO_AF1,
    GPIO_AF2,
    GPIO_AF3,
    GPIO_AF4,
    GPIO_AF5,
    GPIO_AF6,
    GPIO_AF7,
    GPIO_AF8,
    GPIO_AF9,
    GPIO_AF10,
    GPIO_AF11,
    GPIO_AF12,
    GPIO_AF13,
    GPIO_AF14,
    GPIO_AF15
} gpio_af_e;

// how to configure one pin
typedef struct
{
    gpio_pin_t      pin;
    gpio_mode_e     mode;
    gpio_otype_e    otype;
    gpio_speed_e    speed;
    gpio_pull_e     pull;
    gpio_af_e       af;
    gpio_state_e    init_state;     // output level from the first moment
} gpio_config_t;

/** @brief Turn on the clock of a port. */
void gpio_clock_enable(GPIO_TypeDef *port);

/** @brief Turn off the clock of a port. Its registers keep their values. */
void gpio_clock_disable(GPIO_TypeDef *port);

/** @brief Change the mode of a pin (MODER). */
void gpio_set_mode(gpio_pin_t pin, gpio_mode_e mode);

/** @brief Change the output type of a pin (OTYPER). */
void gpio_set_otype(gpio_pin_t pin, gpio_otype_e otype);

/** @brief Change the output speed of a pin (OSPEEDR). */
void gpio_set_speed(gpio_pin_t pin, gpio_speed_e speed);

/** @brief Change the pull resistor of a pin (PUPDR). */
void gpio_set_pull(gpio_pin_t pin, gpio_pull_e pull);

/** @brief Change the alternate function of a pin (AFRL, AFRH). */
void gpio_set_af(gpio_pin_t pin, gpio_af_e af);

/** @brief Drive the pin high or low (BSRR, atomic). */
void gpio_write(gpio_pin_t pin, gpio_state_e state);

/** @brief Turn on the clock of the port and configure one pin. Mode is written last. */
void gpio_init(const gpio_config_t *config);

/** @brief Drive the pin high. */
void gpio_set(gpio_pin_t pin);

/** @brief Drive the pin low. */
void gpio_clear(gpio_pin_t pin);

/** @brief Invert the output of the pin. */
void gpio_toggle(gpio_pin_t pin);

/** @brief Read the level on the pin (IDR). */
gpio_state_e gpio_read(gpio_pin_t pin);

/** @brief Put a pin back to a plain input. The clock of the port stays on. */
void gpio_deinit(gpio_pin_t pin);

/** @brief Call gpio_init for each entry of a table of configs. */
void gpio_init_table(const gpio_config_t *table, uint32_t count);

#endif
