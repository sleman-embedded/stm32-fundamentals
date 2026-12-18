#ifndef REGS_H
#define REGS_H

#include "stm32f1xx.h"

/* values of the MODE field of CRL/CRH (RM0008 9.2.2): input, or output and its speed */
typedef enum
{
    GPIO_MODE_INPUT = 0,            /* 00 */
    GPIO_MODE_OUTPUT_10MHZ = 1,     /* 01 */
    GPIO_MODE_OUTPUT_2MHZ = 2,      /* 10 */
    GPIO_MODE_OUTPUT_50MHZ = 3      /* 11 */
} gpio_mode_e;

#endif
