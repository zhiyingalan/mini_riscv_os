
    . = 0x80000000; /* SBI 加载地址 */

    .text.boot : { *(.text.boot) }
    .text : { *(.text) }
    .rodata : { *(.rodata) }
    .data : { *(.data) }
    . = ALIGN(8);
    _bss = .;
    .bss : { *(.bss) }
    . = ALIGN(8);
    _ebss = .;