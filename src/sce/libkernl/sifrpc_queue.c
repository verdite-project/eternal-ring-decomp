/* libkernl.a(sifrpc.o): sceSifRemoveRpc (0x001D26A8..0x001D2728). */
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

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd) {
    sceSifServeData *s;

    DI();
    s = qd->link;
    if (s == sd) {
        qd->link = s->link;
    } else {
        for (; s != 0; s = s->link) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
        }
    }

    EI();

    return s;
}
