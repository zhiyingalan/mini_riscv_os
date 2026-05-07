#ifndef __CSR_H__
#define __CSR_H__

// Include necessary headers

#define INSERT_FIELD(val, which, fieldval) \
    (((val) & ~(which)) | ((fieldval) * ((which) & ~((which)-1))))

#define PRV_U                (0UL)
#define PRV_S                (1UL)
#define PRV_M                (3UL)

#define MSTATUS_MPP_SHIFT    11
#define MSTATUS_MPP    (3UL << MSTATUS_MPP_SHIFT)
#define MSTATUS_MPIE    0x00000080UL

#define csr_write(csr, val) \
({ \
    unsigned long __val = (unsigned long)(val); \
    __asm__ volatile ("csrw " #csr ", %0" :: "rK"(__val) : "memory"); \
})

#define csr_read(csr) \
({ \
    unsigned long __val; \
    __asm__ volatile ("csrr %0, " #csr : "=r"(__val) :: "memory"); \
    __val; \
})

// Function declarations
// Add your function prototypes here

#endif // __CSR_H__