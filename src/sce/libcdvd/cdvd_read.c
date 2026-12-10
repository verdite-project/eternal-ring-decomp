/* libcdvd.a: sceCdRead (0x001D8F10..0x001D90E0). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

typedef struct {
    int lsn;
    int sectors;
    void *buf;
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
    int *intr_data;
    int *cur_pos;
} CdReadCmd;

extern int ncmd_prechk(int cmd);

extern volatile int D_003513E0;
extern volatile int D_003513EC;
extern sceSifRpcClientData D_01B77300;
extern int D_01B77380[];
extern CdReadCmd D_01B77440;
extern int D_01B777C0;

extern void cd_read_intr(void *pkt);

extern const char D_00357598[];

int sceCdRead(int lsn, int sectors, void *buf, sceCdRMode *mode) {
    int size;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(4) == 0) {
        return 0;
    }

    D_01B77440.lsn = lsn;
    D_01B77440.sectors = sectors;
    D_01B77440.buf = buf;
    D_01B77440.trycount = mode->trycount;
    D_01B77440.spindlctrl = mode->spindlctrl;
    D_01B77440.datapattern = mode->datapattern;
    D_01B77440.intr_data = D_01B77380;
    D_01B77440.cur_pos = &D_01B777C0;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }

    D_01B777C0 = 0;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(D_01B77380, 0x90);
    sceSifWriteBackDCache(&D_01B77440, 0x18);
    sceSifWriteBackDCache(&D_01B777C0, 4);
    if (SCE_CD_debug > 0) {
        printf("call cdread cmd\n");
    }

    sceCdCbfunc_num = 1;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 1, 1, &D_01B77440, 0x18, 0, 0, cd_read_intr, D_01B77380) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    if (SCE_CD_debug > 0) {
        printf(D_00357598);
    }

    SignalSema(D_003513E0);

    return 1;
}
