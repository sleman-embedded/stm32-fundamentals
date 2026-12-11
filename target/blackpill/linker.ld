/* STM32F411CE datasheet (DS10314): memory map, 512 KB flash, 128 KB SRAM */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);        /* Initial SP (end of RAM) */
_min_stack = 0x400;                         /* stack we need: 1 KB */

SECTIONS
{
    .text 0x08000000 :
    {
        KEEP(*(.vectors))
        *(.text*)
    } > FLASH

    .rodata :
    {
        *(.rodata*)
    } > FLASH

    .data :
    {
        . = ALIGN(4);
        _sdata = .;             /* start of .data in RAM */
        *(.data*)
        . = ALIGN(4);
        _edata = .;             /* end of .data in RAM */
    } > RAM AT> FLASH

    _la_data = LOADADDR(.data); /* where .data is in the flash */

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;              /* start of .bss */
        *(.bss*)
        . = ALIGN(4);
        _ebss = .;              /* end of .bss */
    } > RAM

    .stack :
    {
        . = ALIGN(8);
        . = . + _min_stack;     /* reserve the stack */
        . = ALIGN(8);
    } > RAM
}