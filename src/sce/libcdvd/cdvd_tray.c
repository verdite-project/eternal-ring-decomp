/* libcdvd.a: sceCdTrayReq (0x001DA508..0x001DA5F0). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int scmd_prechk(int cmd);

extern int D_01B78580[];

int sceCdTrayReq(int param, unsigned int *traychk) {
    int ret;

    if (scmd_prechk(0x1A) == 0) {
        return -1;
    }

    D_01B78580[0] = param;
    sceSifWriteBackDCache(D_01B78580, 4);
    if (sceSifCallRpc(&_sceCd_cd_scmd, 5, 0, D_01B78580, 4, _sceCd_scmdrdata, 8, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return -1;
    }

    if (traychk != 0) {
        *traychk = *(unsigned int *)((int)(_sceCd_scmdrdata + 1) | 0x20000000);
    }

    ret = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return ret;
}
