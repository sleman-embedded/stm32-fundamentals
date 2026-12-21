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

// how to configure one pin
typedef struct
{
    gpio_pin_t      pin;
    gpio_mode_e     mode;
    gpio_otype_e    otype;
    gpio_speed_e    speed;
    gpio_pull_e     pull;
} gpio_config_t;


// what the driver offers to the application
void gpio_init(const gpio_config_t *config);

void led_on(void);
void led_off(void);
void led_toggle(void);
int button_pressed(void);

#endif