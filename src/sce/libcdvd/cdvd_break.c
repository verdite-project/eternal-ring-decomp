/* libcdvd.a: sceCdBreak (0x001D9EF0, SDK 1.6). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include <libcdvd_internal.h>
#include "sdk/libcdvd.h"

extern int scmd_prechk(int cmd);

int sceCdBreak(void) {
    int *p;

    if (scmd_prechk(0x1E) == 0) {
        return 0;
    }

    p = _sceCd_scmdrdata;
    sceCdCbfunc_num = 8;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x16, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);
        sceCdCbfunc_num = 0;

        return 0;
    }

    sceCdCbfunc_num = 0;
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return *(int *)((int)p | 0x20000000);
}
