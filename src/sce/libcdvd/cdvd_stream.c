/* libcdvd.a: sceCdStream (0x001DA928..0x001DAA88). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

typedef struct {
    int lsn;
    int sectors;
    void *buf;
    int cmd;
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} CdStreamCmd;

extern int ncmd_prechk(int cmd);

extern int D_003513E0;
extern int D_01B77080[];
extern sceSifRpcClientData D_01B77300;
extern CdStreamCmd D_01B78590;
extern const char D_00357598[];

int sceCdStream(int lsn, int sectors, void *buf, int cmd, sceCdRMode *mode) {
    CdStreamCmd *sd;
    int *p;
    int v;

    if (ncmd_prechk(0xF) == 0) {
        return 0;
    }

    if (*(volatile int *)&SCE_CD_debug > 0) {
        printf("call cdreadstm call\n");
    }

    D_01B78590.lsn = lsn;
    sd = &D_01B78590;
    sd->sectors = sectors;
    sd->buf = buf;
    sd->cmd = cmd;
    if (mode != 0) {
        sd->trycount = mode->trycount;
        sd->spindlctrl = mode->spindlctrl;
        sd->datapattern = mode->datapattern;
    }

    if (*(volatile int *)&SCE_CD_debug > 0) {
        printf("call cdreadstm cmd\n");
    }

    sceSifWriteBackDCache(sd, 0x14);
    p = D_01B77080;
    if (sceSifCallRpc(&D_01B77300, 9, 0, sd, 0x14, p, 4, 0, 0) < 0) {
        SignalSema(D_003513E0);

        return 0;
    }

    if (SCE_CD_debug > 0) {
        printf(D_00357598);
    }

    v = *(int *)((int)p | 0x20000000);
    SignalSema(D_003513E0);

    return v;
}
