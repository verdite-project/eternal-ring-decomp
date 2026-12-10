/* libcdvd.a: sceCdGetDiskType..sceCdMmode (0x001D9FA8..0x001DA410). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int scmd_prechk(int cmd);

extern const char D_00357698[];
extern int D_01B78570[];

typedef struct {
    unsigned char data[8];
} CdRI;

typedef struct {
    unsigned char data[16];
} CdRM;

int sceCdGetDiskType(void) {
    if (scmd_prechk(1) == 0) {
        return 0;
    }

    if (sceSifCallRpc(&_sceCd_cd_scmd, 3, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return 0;
    }

    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return *(int *)((int)_sceCd_scmdrdata | 0x20000000);
}

int sceCdStatus(void) {
    int ret;

    if (scmd_prechk(2) == 0) {
        return -1;
    }

    if (sceSifCallRpc(&_sceCd_cd_scmd, 0xC, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);

        return -1;
    }

    ret = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    if (SCE_CD_debug >= 2) {
        printf(D_00357698);
    }

    return ret;
}

int sceCdGetError(void) {
    if (scmd_prechk(3) == 0) {
        return -1;
    }

    if (sceSifCallRpc(&_sceCd_cd_scmd, 4, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);

        return -1;
    }

    SignalSema(*(volatile int *)&_sceCd_scmd_semid);

    return *(int *)((int)_sceCd_scmdrdata | 0x20000000);
}

int _sceCdRI(CdRI *buf, int *stat) {
    int *p;
    int ret;

    if (scmd_prechk(4) == 0) {
        return 0;
    }

    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 6, 0, 0, 0, p, 0x10, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);

        return 0;
    }

    *buf = *(CdRI *)((int)(p + 2) | 0x20000000);
    *stat = *(int *)((int)(p + 1) | 0x20000000);
    ret = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_scmd_semid);

    return ret;
}

int _sceCdRM(CdRM *buf, int *stat) {
    int *p;
    int ret;

    if (scmd_prechk(5) == 0) {
        return 0;
    }

    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x1A, 0, 0, 0, p, 0x18, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);

        return 0;
    }

    *buf = *(CdRM *)((int)(p + 2) | 0x20000000);
    *stat = *(int *)((int)(p + 1) | 0x20000000);
    ret = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_scmd_semid);

    return ret;
}

int sceCdMmode(int media) {
    int ret;

    if (scmd_prechk(0x22) == 0) {
        return 0;
    }

    D_01B78570[0] = media;
    sceSifWriteBackDCache(D_01B78570, 4);
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x22, 0, D_01B78570, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);

        return 0;
    }

    ret = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);

    return ret;
}
