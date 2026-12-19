#include <stdint.h>

/* from the linker script */
extern uint32_t _la_data;   /* .data in flash */
extern uint32_t _sdata;     /* .data in RAM, start */
extern uint32_t _edata;     /* .data in RAM, end */
extern uint32_t _sbss;      /* .bss, start */
extern uint32_t _ebss;      /* .bss, end */
extern uint32_t _estack;    /* end of RAM */

int main(void);

void Default_Handler(void)
{
    while(1)        /* an interrupt with no handler */
    {
    }
}

/* every handler is weak: a function with the same name replaces it */
void NMI_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)             __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)             __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)            __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)                __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)               __attribute__((weak, alias("Default_Handler")));

void WWDG_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void SPI4_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void SPI5_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));

void Reset_Handler(void)
{
    uint32_t *src = &_la_data;
    uint32_t *dst = &_sdata;
    uint32_t size = &_edata - &_sdata; /* in words */

    for(uint32_t i = 0; i < size; i++)
    {
        dst[i] = src[i];                /* copy .data */
    }

    dst = &_sbss;
    size = &_ebss - &_sbss;

    for(uint32_t i = 0; i < size; i++)
    {
        dst[i] = 0;
    }

    main();

    while(1);                       /* if main ever returns */
}

/* vector table (RM0383 Table 37) */
__attribute__((section(".vectors")))
void *vectors[] = {
    &_estack,                       /* 0x00 initial SP: end of RAM */
    Reset_Handler,                  /* 0x04 */
    NMI_Handler,                    /* 0x08 */
    HardFault_Handler,              /* 0x0C */
    MemManage_Handler,              /* 0x10 */
    BusFault_Handler,               /* 0x14 */
    UsageFault_Handler,             /* 0x18 */
    0,                              /* 0x1C reserved */
    0,                              /* 0x20 reserved */
    0,                              /* 0x24 reserved */
    0,                              /* 0x28 reserved */
    SVC_Handler,                    /* 0x2C */
    DebugMon_Handler,               /* 0x30 */
    0,                              /* 0x34 reserved */
    PendSV_Handler,                 /* 0x38 */
    SysTick_Handler,                /* 0x3C */
    WWDG_IRQHandler,                /* 0x040 position 0 */
    PVD_IRQHandler,                 /* 0x044 position 1 */
    TAMP_STAMP_IRQHandler,          /* 0x048 position 2 */
    RTC_WKUP_IRQHandler,            /* 0x04C position 3 */
    FLASH_IRQHandler,               /* 0x050 position 4 */
    RCC_IRQHandler,                 /* 0x054 position 5 */
    EXTI0_IRQHandler,               /* 0x058 position 6 */
    EXTI1_IRQHandler,               /* 0x05C position 7 */
    EXTI2_IRQHandler,               /* 0x060 position 8 */
    EXTI3_IRQHandler,               /* 0x064 position 9 */
    EXTI4_IRQHandler,               /* 0x068 position 10 */
    DMA1_Stream0_IRQHandler,        /* 0x06C position 11 */
    DMA1_Stream1_IRQHandler,        /* 0x070 position 12 */
    DMA1_Stream2_IRQHandler,        /* 0x074 position 13 */
    DMA1_Stream3_IRQHandler,        /* 0x078 position 14 */
    DMA1_Stream4_IRQHandler,        /* 0x07C position 15 */
    DMA1_Stream5_IRQHandler,        /* 0x080 position 16 */
    DMA1_Stream6_IRQHandler,        /* 0x084 position 17 */
    ADC_IRQHandler,                 /* 0x088 position 18 */
    0,                              /* 0x08C position 19 reserved */
    0,                              /* 0x090 position 20 reserved */
    0,                              /* 0x094 position 21 reserved */
    0,                              /* 0x098 position 22 reserved */
    EXTI9_5_IRQHandler,             /* 0x09C position 23 */
    TIM1_BRK_TIM9_IRQHandler,       /* 0x0A0 position 24 */
    TIM1_UP_TIM10_IRQHandler,       /* 0x0A4 position 25 */
    TIM1_TRG_COM_TIM11_IRQHandler,  /* 0x0A8 position 26 */
    TIM1_CC_IRQHandler,             /* 0x0AC position 27 */
    TIM2_IRQHandler,                /* 0x0B0 position 28 */
    TIM3_IRQHandler,                /* 0x0B4 position 29 */
    TIM4_IRQHandler,                /* 0x0B8 position 30 */
    I2C1_EV_IRQHandler,             /* 0x0BC position 31 */
    I2C1_ER_IRQHandler,             /* 0x0C0 position 32 */
    I2C2_EV_IRQHandler,             /* 0x0C4 position 33 */
    I2C2_ER_IRQHandler,             /* 0x0C8 position 34 */
    SPI1_IRQHandler,                /* 0x0CC position 35 */
    SPI2_IRQHandler,                /* 0x0D0 position 36 */
    USART1_IRQHandler,              /* 0x0D4 position 37 */
    USART2_IRQHandler,              /* 0x0D8 position 38 */
    0,                              /* 0x0DC position 39 reserved */
    EXTI15_10_IRQHandler,           /* 0x0E0 position 40 */
    RTC_Alarm_IRQHandler,           /* 0x0E4 position 41 */
    OTG_FS_WKUP_IRQHandler,         /* 0x0E8 position 42 */
    0,                              /* 0x0EC position 43 reserved */
    0,                              /* 0x0F0 position 44 reserved */
    0,                              /* 0x0F4 position 45 reserved */
    0,                              /* 0x0F8 position 46 reserved */
    DMA1_Stream7_IRQHandler,        /* 0x0FC position 47 */
    0,                              /* 0x100 position 48 reserved */
    SDIO_IRQHandler,                /* 0x104 position 49 */
    TIM5_IRQHandler,                /* 0x108 position 50 */
    SPI3_IRQHandler,                /* 0x10C position 51 */
    0,                              /* 0x110 position 52 reserved */
    0,                              /* 0x114 position 53 reserved */
    0,                              /* 0x118 position 54 reserved */
    0,                              /* 0x11C position 55 reserved */
    DMA2_Stream0_IRQHandler,        /* 0x120 position 56 */
    DMA2_Stream1_IRQHandler,        /* 0x124 position 57 */
    DMA2_Stream2_IRQHandler,        /* 0x128 position 58 */
    DMA2_Stream3_IRQHandler,        /* 0x12C position 59 */
    DMA2_Stream4_IRQHandler,        /* 0x130 position 60 */
    0,                              /* 0x134 position 61 reserved */
    0,                              /* 0x138 position 62 reserved */
    0,                              /* 0x13C position 63 reserved */
    0,                              /* 0x140 position 64 reserved */
    0,                              /* 0x144 position 65 reserved */
    0,                              /* 0x148 position 66 reserved */
    OTG_FS_IRQHandler,              /* 0x14C position 67 */
    DMA2_Stream5_IRQHandler,        /* 0x150 position 68 */
    DMA2_Stream6_IRQHandler,        /* 0x154 position 69 */
    DMA2_Stream7_IRQHandler,        /* 0x158 position 70 */
    USART6_IRQHandler,              /* 0x15C position 71 */
    I2C3_EV_IRQHandler,             /* 0x160 position 72 */
    I2C3_ER_IRQHandler,             /* 0x164 position 73 */
    0,                              /* 0x168 position 74 reserved */
    0,                              /* 0x16C position 75 reserved */
    0,                              /* 0x170 position 76 reserved */
    0,                              /* 0x174 position 77 reserved */
    0,                              /* 0x178 position 78 reserved */
    0,                              /* 0x17C position 79 reserved */
    0,                              /* 0x180 position 80 reserved */
    FPU_IRQHandler,                 /* 0x184 position 81 */
    0,                              /* 0x188 position 82 reserved */
    0,                              /* 0x18C position 83 reserved */
    SPI4_IRQHandler,                /* 0x190 position 84 */
    SPI5_IRQHandler                 /* 0x194 position 85 */
};