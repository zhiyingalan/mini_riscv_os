# 编写sbi启动代码
.section ".text.boot"
.global _start
_start:

    # 禁止M模式所有中断
    csrw mie, zero
    # 设置栈顶
    la sp, stack_top
    li t0, 4096
    add sp, sp, t0

    tail sbi_main


.section .data
.align 12
.global stack_top
stack_top:
    .skip 4096
