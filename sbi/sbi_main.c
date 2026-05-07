
#include "csr.h"

#define FW_BASE_ADDR 0x80200000

void sbi_main(void)
{
    unsigned long val;
    
    val = csr_read(mstatus);
    val = INSERT_FIELD(val, MSTATUS_MPP, PRV_S);
    val = INSERT_FIELD(val, MSTATUS_MPIE, 0);
    csr_write(mstatus, val);

    csr_write(mepc, FW_BASE_ADDR);
    /* 设置M模式的Exception Program Counter，用于mret跳转 */
    /* 设置S模式异常向量表入口*/
    csr_write(stvec, FW_BASE_ADDR);
    /* 关闭S模式的中断*/
    csr_write(sie, 0);
    /* 关闭S模式的页表转换 */
    csr_write(satp, 0);

    asm volatile("mret");

}