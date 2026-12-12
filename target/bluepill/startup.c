#include <stdint.h>

/* from the linker script */
extern uint32_t _la_data;   /* .data in flash */
extern uint32_t _sdata;     /* .data in RAM, start */
extern uint32_t _edata;     /* .data in RAM, end */
extern uint32_t _sbss;      /* .bss, start */
extern uint32_t _ebss;      /* .bss, end */
extern uint32_t _estack;    /* end of RAM */

int main(void);
void hard_fault_handler(void);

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

/* the first entries of the vector table */
__attribute__((section(".vectors")))
void *vectors[] = {
    &_estack,               /* initial SP: end of RAM */
    reset_handler,          /* reset vector: first code to run */
    0,                      /* NMI: not used yet */
    hard_fault_handler      /* HardFault: a fault we can't handle */
};
