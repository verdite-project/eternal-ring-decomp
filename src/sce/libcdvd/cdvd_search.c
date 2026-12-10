/* libcdvd.a: sceCdSearchFile (0x001D8700..0x001D89F0). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

typedef struct sceCdlFILE {
    unsigned char b[0x20];
} sceCdlFILE;

typedef struct {
    unsigned char file[0x20];
    char name[0x100];
    void *addr;
} CdSearchReq;

extern int D_003513D8;
extern int D_003513E0;
extern int D_003513F8;
extern int sceCdAppThreadId;
extern struct ThreadParam sceCdAppThreadStat;
extern CdSearchReq D_01B77180;
extern int D_01B772C0[];
extern sceSifRpcClientData D_01B77328;

int sceCdSearchFile(sceCdlFILE *fp, const char *name) {
    char *req;
    int w;
    int i;
    int v;

    cmd_sem_init();
    if (D_003513E0 != PollSema(*(volatile int *)&D_003513E0)) {
        return 0;
    }

    D_003513D8 = 1;
    ReferThreadStatus(sceCdAppThreadId, &sceCdAppThreadStat);
    if (sceCdSync(1) != 0) {
        SignalSema(*(volatile int *)&D_003513E0);

        return 0;
    }

    sceSifInitRpc(0);
    if (D_003513F8 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_01B77328, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    printf("Libcdvd bind err CdSearchFile\n");
                }

                for (w = 0x100000; --w != -1;) {
                }
            } else {
                if (D_01B77328.serve != 0) {
                    D_003513F8 = 0;
                    break;
                }

                for (w = 0x100000; --w != -1;) {
                }
            }
        }
    }

    for (i = 0; i < 0x100; i++) {
        if ((D_01B77180.name[i] = name[i]) == 0) {
            break;
        }
    }

    if (i == 0x100) {
        D_01B77180.name[i - 1] = 0;
    }

    req = (char *)&D_01B77180;
    *(char **)(req + 0x120) = req;
    if (SCE_CD_debug > 0) {
        printf("ee call cmd search %s\n", req + 0x20);
    }

    sceSifWriteBackDCache(req, 0x124);
    if (sceSifCallRpc(&D_01B77328, 0, 0, req, 0x124, D_01B772C0, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&D_003513E0);

        return 0;
    }

    *fp = *(sceCdlFILE *)((unsigned int)req | 0x20000000);
    if (SCE_CD_debug > 0) {
        printf("search name %s\n", (char *)fp + 8);
    }

    if (SCE_CD_debug > 0) {
        printf("search size %d\n", ((int *)fp)[1]);
    }

    if (SCE_CD_debug > 0) {
        printf("search loc lbn %d\n", ((int *)fp)[0]);
    }

    v = *(int *)((unsigned int)D_01B772C0 | 0x20000000);
    SignalSema(*(volatile int *)&D_003513E0);

    return v;
}
