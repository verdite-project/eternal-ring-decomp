/* libcdvd.a: ncmd_prechk (0x001D89F0..0x001D8B70). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int D_003513D8;
extern int D_003513E0;
extern int D_003513FC;
extern int sceCdAppThreadId;
extern struct ThreadParam sceCdAppThreadStat;
extern sceSifRpcClientData D_01B77300;

int ncmd_prechk(int cmd) {
    int w;

    cmd_sem_init();
    if (D_003513E0 != PollSema(*(volatile int *)&D_003513E0)) {
        if (*(volatile int *)&SCE_CD_debug > 0) {
            printf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, D_003513D8);
        }

        return 0;
    }

    D_003513D8 = cmd;
    ReferThreadStatus(sceCdAppThreadId, &sceCdAppThreadStat);
    if (sceCdSync(1) != 0) {
        SignalSema(*(volatile int *)&D_003513E0);

        return 0;
    }

    sceSifInitRpc(0);
    if (D_003513FC < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_01B77300, 0x80000595, 0) < 0) {
                if (*(volatile int *)&SCE_CD_debug > 0) {
                    printf("Libcdvd bind err N CMD\n");
                }

                for (w = 0x100000; --w != -1;) {
                }
            } else {
                if (D_01B77300.serve != 0) {
                    D_003513FC = 0;
                    break;
                }

                for (w = 0x100000; --w != -1;) {
                }
            }
        }
    }

    return 1;
}
