/* libcdvd.a: scmd_prechk (0x001D98D8..0x001D9A54). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int D_003513D4;
extern int D_00351404;
extern int sceCdAppThreadId;
extern struct ThreadParam sceCdAppThreadStat;

int scmd_prechk(int cmd) {
    int w;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(*(volatile int *)&_sceCd_scmd_semid)) {
        if (*(volatile int *)&SCE_CD_debug > 0) {
            printf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, D_003513D4);
        }

        return 0;
    }

    D_003513D4 = cmd;
    ReferThreadStatus(sceCdAppThreadId, &sceCdAppThreadStat);
    if (sceCdSyncS(1) != 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return 0;
    }

    sceSifInitRpc(0);
    if (D_00351404 < 0) {
        for (;;) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
                if (*(volatile int *)&SCE_CD_debug > 0) {
                    printf("Libcdvd bind err S cmd\n");
                }

                for (w = 0x100000; --w != -1;) {
                }
            } else {
                if (_sceCd_cd_scmd.serve != 0) {
                    D_00351404 = 0;
                    break;
                }

                for (w = 0x100000; --w != -1;) {
                }
            }
        }
    }

    return 1;
}
