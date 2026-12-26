#ifndef DRIVER_GPIO_H
#define DRIVER_GPIO_H

#include <stdint.h>
#include "stm32f1xx.h"

/* pin number inside a port */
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

/* a pin is a port and a number */
typedef struct
{
    GPIO_TypeDef     *port;
    gpio_pin_number_e number;
} gpio_pin_t;

/* logic level of a pin */
typedef enum
{
    GPIO_STATE_LOW = 0,
    GPIO_STATE_HIGH = 1
} gpio_state_e;

/* values of the MODE field of CRL/CRH (RM0008 9.2.2): input, or output and its speed */
typedef enum
{
    GPIO_MODE_INPUT = 0,            /* 00 */
    GPIO_MODE_OUTPUT_10MHZ = 1,     /* 01 */
    GPIO_MODE_OUTPUT_2MHZ = 2,      /* 10 */
    GPIO_MODE_OUTPUT_50MHZ = 3      /* 11 */
} gpio_mode_e;

/* values of the CNF field of CRL/CRH in output mode (RM0008 9.2.2) */
typedef enum
{
    GPIO_CNF_OUT_PP = 0,            /* 00: push-pull, drives high and low */
    GPIO_CNF_OUT_OD = 1,            /* 01: open-drain, drives low only */
    GPIO_CNF_OUT_AF_PP = 2,         /* 10: alternate function push-pull */
    GPIO_CNF_OUT_AF_OD = 3          /* 11: alternate function open-drain */
} gpio_cnf_out_e;

/* how to configure one pin */
typedef struct
{
    gpio_pin_t      pin;
    gpio_mode_e     mode;
    gpio_cnf_out_e  cnf;
} gpio_config_t;


/** @brief Turn on the clock of a port (RCC_APB2ENR). */
void gpio_clock_enable(GPIO_TypeDef *port);

/** @brief Turn off the clock of a port. Its registers keep their values. */
void gpio_clock_disable(GPIO_TypeDef *port);

/** @brief Put every register of a port back to its reset value (RCC_APB2RSTR). */
void gpio_port_reset(GPIO_TypeDef *port);

/** @brief Turn on the clock of the port and configure one pin (CRL/CRH). */
void gpio_init(const gpio_config_t *config);

/** @brief Call gpio_init for each entry of a table of configs. */
void gpio_init_table(const gpio_config_t *table, uint32_t count);

/** @brief Drive the pin high (BSRR, atomic). */
void gpio_set(gpio_pin_t pin);

/** @brief Drive the pin low (BSRR, atomic). */
void gpio_clear(gpio_pin_t pin);

/** @brief Drive the pin high or low. */
void gpio_write(gpio_pin_t pin, gpio_state_e state);

/** @brief Invert the output of the pin. */
void gpio_toggle(gpio_pin_t pin);

/** @brief Read the level on the pin (IDR). */
gpio_state_e gpio_read(gpio_pin_t pin);

/** @brief Read the mode of the pin back from CRL/CRH. */
gpio_mode_e gpio_get_mode(gpio_pin_t pin);

#endif
