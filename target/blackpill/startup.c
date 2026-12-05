#include <stdint.h>

/* from the linker script */
extern uint32_t _la_data;   /* .data in flash */
extern uint32_t _sdata;     /* .data in RAM, start */
extern uint32_t _edata;     /* .data in RAM, end */
extern uint32_t _sbss;      /* .bss, start */
extern uint32_t _ebss;      /* .bss, end */

int main(void);

void reset_handler(void)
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

/* stack pointer + reset vector */
__attribute__((section(".vectors")))
void *vectors[] = {
    (void *)0x20020000,     /* Initial SP: end of RAM (0x20000000 + 128 KB) */
    reset_handler           /* reset vector: first code to run */
};
