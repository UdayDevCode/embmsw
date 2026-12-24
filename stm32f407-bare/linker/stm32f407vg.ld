ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
    CCM   (rw)  : ORIGIN = 0x10000000, LENGTH = 64K   /* no DMA access */
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector : { . = ALIGN(4); KEEP(*(.isr_vector)) . = ALIGN(4); } > FLASH
    .text       : { . = ALIGN(4); *(.text*) . = ALIGN(4); } > FLASH
    .rodata     : { . = ALIGN(4); *(.rodata*) . = ALIGN(4); } > FLASH
    .ARM.exidx  : { *(.ARM.exidx*) } > FLASH

    _sidata = LOADADDR(.data);
    .data : { . = ALIGN(4); _sdata = .; *(.data*) . = ALIGN(4); _edata = .; } > SRAM AT > FLASH
    .bss (NOLOAD) : { . = ALIGN(4); _sbss = .; *(.bss*) *(COMMON) . = ALIGN(4); _ebss = .; } > SRAM

    /* Fail the link if less than 4K is left for the stack */
    ASSERT(_ebss + 4K <= _estack, "not enough RAM for stack")
}
