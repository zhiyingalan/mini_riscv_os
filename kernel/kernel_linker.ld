SECTIONS
{
    . = 0x80200000; /* 内核加载地址 */

    /* 引导代码 */
    _text_boot = .;
    .text.boot : { *(.text.boot) }
    _etext_boot = .;

    /* 代码段 */
    . = ALIGN(8);
    _text = .;
    .text : { *(.text) }
    . = ALIGN(8);
    _etext = .;

    /* 数据段 */
    _data = .;
    .data : { *(.data) }
    _edata = .;

    /* bss 段 */
    /* 起始地址8对齐 */
    . = ALIGN(8);
    _bss = .;
    .bss : { *(.bss) }
    . = ALIGN(8);
    _ebss = .;

}