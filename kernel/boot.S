.section ".text.boot"

.global _start
_start:
    # 禁止S模式所有中断
    csrw sie, zero
    la sp, stack_top
    li t0, 4096
    add sp, sp, t0

    tail kernel_main



.section .data
.align 12
.global stack_top
stack_top:
    .skip 4096
