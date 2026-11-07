ENTRY(_start)

SECTIONS
{
    . = 2M;
    
    .multiboot : ALIGN(4K)
    {
        . = ALIGN(8);
        KEEP(*(.multiboot));
    }

    .text : ALIGN(4K)
    {
        *(.text .text*);
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata .rodata*);
    }

    .data : ALIGN(4K)
    {
        *(.data .data*);
    }
    
    .bss : ALIGN(4K)
    {
        _bss_begin = .;
        *(COMMON)
        *(.bss .bss*);
        _bss_end = .;
    }
}