#include "types.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

static inline void CdRead_SetCommandInline(int lsn, int sectors, void *buf, sceCdRMode *mode) {
    D_01B77440.lsn = lsn;
    D_01B77440.sectors = sectors;
    D_01B77440.buf = (unsigned int)(uptr)buf;
    D_01B77440.mode.trycount = mode->trycount;
    D_01B77440.mode.spindlctrl = mode->spindlctrl;
    D_01B77440.mode.datapattern = mode->datapattern;
    D_01B77440.intr_data = (unsigned int)(uptr)D_01B77380;
    D_01B77440.cur_pos = (unsigned int)(uptr)&D_01B777C0;
}

int sceCdRead(int lsn, int sectors, void *buf, sceCdRMode *mode) {
    int size;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(4) == 0) {
        return 0;
    }

    CdRead_SetCommandInline(lsn, sectors, buf, mode);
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
    sceSifWriteBackDCache(D_01B77380, sizeof(D_01B77380));
    sceSifWriteBackDCache(&D_01B77440, sizeof(CdReadCmd));
    sceSifWriteBackDCache(&D_01B777C0, sizeof(D_01B777C0));
    if (SCE_CD_debug > 0) {
        printf("call cdread cmd\n");
    }

    sceCdCbfunc_num = 1;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 1, 1, &D_01B77440, sizeof(CdReadCmd), 0, 0, cd_read_intr,
                D_01B77380) < 0) {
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

int sceCdReadIOPm(int lsn, int sectors, void *buf, sceCdRMode *mode) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(5) == 0) {
        return 0;
    }

    CdRead_SetCommandInline(lsn, sectors, buf, mode);
    sceSifWriteBackDCache(&D_01B77440, sizeof(CdReadCmd));
    sceCdCbfunc_num = 1;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 13, 1, &D_01B77440, sizeof(CdReadCmd), 0, 0, cd_callback,
                (void *)&sceCdCbfunc_num) < 0) {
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
