/* libcdvd.a: sceCdDiskReady (0x001D9CF8..0x001D9EEC). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int D_00351408;
extern sceSifRpcClientData D_01B784B0;
extern int D_01B78560;

int sceCdDiskReady(int mode) {
    int w;

    if (SCE_CD_debug > 0) {
        printf("DiskReady 0\n");
    }

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(*(volatile int *)&_sceCd_scmd_semid)) {
        return 6;
    }

    if (sceCdSyncS(1) != 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return (mode != 8) ? 6 : -1;
    }

    sceSifInitRpc(0);
    if (D_00351408 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_01B784B0, 0x8000059A, 0) < 0) {
                if (*(volatile int *)&SCE_CD_debug > 0) {
                    printf("Libcdvd bind err CdDiskReady\n");
                }

                for (w = 0x100000; --w != -1;) {
                }
            } else {
                if (D_01B784B0.serve != 0) {
                    D_00351408 = 0;
                    break;
                }

                for (w = 0x100000; --w != -1;) {
                }
            }
        }
    }

    D_01B78560 = mode;
    sceSifWriteBackDCache(&D_01B78560, 4);
    if (sceSifCallRpc(&D_01B784B0, 0, 0, &D_01B78560, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return (mode != 8) ? 6 : -1;
    }

    if (SCE_CD_debug > 0) {
        printf("DiskReady ended\n");
    }

    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
}
