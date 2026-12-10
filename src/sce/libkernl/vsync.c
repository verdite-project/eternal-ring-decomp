/* libkernl.a(glue.o): VSync, VSync2 (0x001D05D0..0x001D0660). */
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"

void VSync(void) {
    volatile int *stat = INTC_STAT;

    *stat = 4;
    while ((*stat & 4) == 0) {
    }

    *stat = 4;
}

long long VSync2(void) {
    volatile unsigned int flag;
    volatile unsigned long count;
    volatile int *stat;

    SetVSyncFlag((unsigned int *)&flag, (unsigned long *)&count);
    flag = 0;
    stat = INTC_STAT;
    *stat = 4;
    while ((*stat & 4) == 0 && flag == 0) {
    }

    *stat = 4;

    return count;
}
