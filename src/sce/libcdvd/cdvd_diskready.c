#include "types.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

int sceCdInit(int mode) {
    int status;
    int count;
    int debug;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }

    sceSifInitRpc(0);
    sceCdAppThreadId = GetThreadId();
    D_003513F0 = 1;
    D_003513F8 = -1;
    D_003513FC = -1;
    D_00351400 = -1;
    D_00351404 = -1;
    D_00351408 = -1;
    D_0035140C = -1;
    D_00351414++;
    D_00351410 = -1;
    D_003513F4 = -1;
    /* Failed and incomplete binds use separate countdown delays. */
    for (;;) {
        status = sceSifBindRpc(&D_01B78488, 0x80000592, 0);
        if (status < 0) {
            if (SCE_CD_debug > 0) {
                printf("Libcdvd bind err %d CD_Init %d\n", status, D_00351414);
            }

            for (count = 0x100000; --count != -1;) {
            }
        } else {
            if (D_01B78488.serve != 0) {
                D_00351410 = 0;
                goto bound;
            }

            for (count = 0x100000; --count != -1;) {
            }
        }
    }

bound:
    D_01B78550 = mode;
    sceSifWriteBackDCache(&D_01B78550, sizeof(D_01B78550));
    if (sceSifCallRpc(&D_01B78488, 0, 0, &D_01B78550, sizeof(D_01B78550), _sceCd_scmdrdata, 16, 0,
                0) < 0) {
        D_003513F0 = 0;

        return 0;
    }

    debug = *(int *)((uptr)&_sceCd_scmdrdata[3] | EE_UNCACHED_ALIAS);
    /* Keep both response tests. A combined test loses the first branch. */
    if (debug != 0xFF) {
        if (debug == 0xFE) {
            SCE_CD_debug = 1;
        }
    }

    D_003513F0 = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            printf("Libcdvd Exit\n");
        }

        cdvd_exit();
        D_003513E0 = -1;
        _sceCd_scmd_semid = -1;
        D_003513E8 = -1;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }

    return 1;
}

int sceCdDiskReady(int mode) {
    int w;

    if (SCE_CD_debug > 0) {
        printf("DiskReady 0\n");
    }

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        return 6;
    }

    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCd_scmd_semid);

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
        SignalSema(_sceCd_scmd_semid);

        return (mode != 8) ? 6 : -1;
    }

    if (SCE_CD_debug > 0) {
        printf("DiskReady ended\n");
    }

    SignalSema(_sceCd_scmd_semid);

    return *(int *)((uptr)_sceCd_scmdrdata | EE_UNCACHED_ALIAS);
}
