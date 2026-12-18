#ifndef REGS_H
#define REGS_H

#include <stdint.h>

/* RCC register map of the F103 (RM0008 7.3.11), up to the enable registers: no holes */
typedef struct
{
    volatile uint32_t CR;           /* 0x00 */
    volatile uint32_t CFGR;         /* 0x04 */
    volatile uint32_t CIR;          /* 0x08 */
    volatile uint32_t APB2RSTR;     /* 0x0C */
    volatile uint32_t APB1RSTR;     /* 0x10 */
    volatile uint32_t AHBENR;       /* 0x14 */
    volatile uint32_t APB2ENR;      /* 0x18 */
    volatile uint32_t APB1ENR;      /* 0x1C */
} rcc_regs_t;

#define RCC ((rcc_regs_t *)0x40021000)     /* base of the RCC (RM0008 Table 3) */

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

/* values of the MODE field of CRL/CRH (RM0008 9.2.2): input, or output and its speed */
typedef enum
{
    GPIO_MODE_INPUT = 0,            /* 00 */
    GPIO_MODE_OUTPUT_10MHZ = 1,     /* 01 */
    GPIO_MODE_OUTPUT_2MHZ = 2,      /* 10 */
    GPIO_MODE_OUTPUT_50MHZ = 3      /* 11 */
} gpio_mode_e;

#endif
