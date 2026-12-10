/* libcdvd.a: sceCdReadClock (0x001DA410). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include <libcdvd_internal.h>
#include "sdk/libcdvd.h"

extern int scmd_prechk(int cmd);

typedef struct sceCdCLOCK {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

int sceCdReadClock(sceCdCLOCK *clock) {
    int *p;
    int v;

    if (scmd_prechk(0xF) == 0) {
        return 0;
    }

    if (SCE_CD_debug > 0) {
        printf("Libcdvd call Clock read 1\n");
    }

    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, p, 0x10, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return 0;
    }

    *clock = *(sceCdCLOCK *)((int)(p + 1) | 0x20000000);
    if (SCE_CD_debug > 0) {
        printf("Libcdvd call Clock read 2\n");
    }

    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return v;
}
