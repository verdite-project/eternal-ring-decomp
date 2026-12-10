/* libkernl.a(sifrpc.o): sceSifGetNextRequest (0x001D27B0..0x001D2800). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

#define DI()                                  \
    __asm__ __volatile__(".set noreorder\n\t" \
                         "lui $3, 0x1\n\t"    \
                         "nop\n"              \
                         "1:\n\t"             \
                         "di\n\t"             \
                         "sync.p\n\t"         \
                         "mfc0 $2, $12\n\t"   \
                         "and $2, $2, $3\n\t" \
                         "nop\n\t"            \
                         "bnez $2, 1b\n\t"    \
                         "nop\n\t"            \
                         ".set reorder"       \
            :                                 \
            :                                 \
            : "$2", "$3", "memory")

#define EI() __asm__ __volatile__("ei" : : : "memory")

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd) {
    sceSifServeData *sd;

    DI();
    sd = qd->start;
    if (sd == 0) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = sd->next;
    }

    EI();

    return sd;
}
