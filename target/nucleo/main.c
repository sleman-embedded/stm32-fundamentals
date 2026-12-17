#include <stdint.h>

// RCC register map (RM0368 6.3.22), up to the enable registers
typedef struct
{
    volatile uint32_t CR;           // 0x00
    volatile uint32_t PLLCFGR;      // 0x04
    volatile uint32_t CFGR;         // 0x08
    volatile uint32_t CIR;          // 0x0C
    volatile uint32_t AHB1RSTR;     // 0x10
    volatile uint32_t AHB2RSTR;     // 0x14
    uint32_t RESERVED0[2];          // 0x18, 0x1C
    volatile uint32_t APB1RSTR;     // 0x20
    volatile uint32_t APB2RSTR;     // 0x24
    uint32_t RESERVED1[2];          // 0x28, 0x2C
    volatile uint32_t AHB1ENR;      // 0x30
    volatile uint32_t AHB2ENR;      // 0x34
    uint32_t RESERVED2[2];          // 0x38, 0x3C
    volatile uint32_t APB1ENR;      // 0x40
    volatile uint32_t APB2ENR;      // 0x44
} rcc_regs_t;

#define RCC ((rcc_regs_t *)0x40023800)     // base of the RCC (RM0368 Table 1)

// GPIO register map (RM0368 8.4.11)
typedef struct
{
    volatile uint32_t MODER;        // 0x00
    volatile uint32_t OTYPER;       // 0x04
    volatile uint32_t OSPEEDR;      // 0x08
    volatile uint32_t PUPDR;        // 0x0C
    volatile uint32_t IDR;          // 0x10
    volatile uint32_t ODR;          // 0x14
    volatile uint32_t BSRR;         // 0x18
    volatile uint32_t LCKR;         // 0x1C
    volatile uint32_t AFR[2];       // 0x20 AFRL, 0x24 AFRH
} gpio_regs_t;

#define GPIOA ((gpio_regs_t *)0x40020000)  // base of port A (RM0368 Table 1)
#define GPIOC ((gpio_regs_t *)0x40020800)  // base of port C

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

const uint8_t pattern[] = {6, 1, 1, 1};     // blink pattern in steps
uint32_t unit = 200000;                     // length of one step
uint32_t step;                              // where we are in the pattern

/* LED LD2 on PA5, active high (Nucleo schematic) */
static void led_init(void)
{
    RCC->AHB1ENR |= (1U << 0);                          // GPIOAEN = 1: clock on
    GPIOA->MODER &= ~(0x3U << 10);                      // MODER5: clear the field
    GPIOA->MODER |= ((uint32_t)GPIO_MODE_OUTPUT << 10); // MODER5 = 01: output
}

static void led_toggle(void)
{
    GPIOA->ODR ^= (1U << 5);         // ODR5: PA5 high or low
}

static void led_on(void)
{
    GPIOA->BSRR = (1U << 5);         // BS5: PA5 high, LED on
}

static void led_off(void)
{
    GPIOA->BSRR = (1U << (5 + 16));  // BR5: PA5 low, LED off
}

// B1 on PC13, to GND when pressed, external pull-up (Nucleo schematic)
static void button_init(void)
{
    RCC->AHB1ENR |= (1U << 2);       // GPIOCEN = 1: clock on
    GPIOC->MODER &= ~(0x3U << 26);   // MODER13 = 00: input
}

static int button_pressed(void)
{
    return (GPIOC->IDR & (1U << 13)) == 0;   // IDR13 = 0: pressed
}

static void delay(uint32_t count)
{
    for(volatile uint32_t i = 0; i < count; i++)
    {
    }
}

void hard_fault_handler(void)
{
    while(1)                    // fast blink: something went wrong
    {
        led_toggle();
        delay(50000);
    }
}

int main(void)
{
    led_init();
    button_init();

    while(1)
    {
        if(step % 2 == 0)
        {
            led_on();
        }
        else
        {
            led_off();
        }

        uint32_t length = pattern[step] * unit;
        if(button_pressed())
        {
            length = length / 4;    // B1 held: 4 times faster
        }
        delay(length);

        step = (step + 1) % sizeof(pattern);
    }
}
