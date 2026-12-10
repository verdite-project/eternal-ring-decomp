/* libcdvd.a: sceCdSeek..sceCdPause (0x001D9498..0x001D97C8). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int ncmd_prechk(int cmd);

extern volatile int D_003513E0;
extern volatile int D_003513EC;
extern sceSifRpcClientData D_01B77300;
extern int D_01B78010;

extern void cd_callback(void *data);

int sceCdSeek(int lsn) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(9) == 0) {
        return 0;
    }

    D_01B78010 = lsn;
    sceSifWriteBackDCache(&D_01B78010, 4);
    sceCdCbfunc_num = 4;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 5, 1, &D_01B78010, 4, 0, 0, cd_callback,
                (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    SignalSema(D_003513E0);

    return 1;
}

int sceCdStandby(void) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(0xA) == 0) {
        return 0;
    }

    sceCdCbfunc_num = 5;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 6, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    SignalSema(D_003513E0);

    return 1;
}

int sceCdStop(void) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(0xB) == 0) {
        return 0;
    }

    sceCdCbfunc_num = 6;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 7, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    SignalSema(D_003513E0);

    return 1;
}

int sceCdPause(void) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(0xC) == 0) {
        return 0;
    }

    sceCdCbfunc_num = 7;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 8, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    SignalSema(D_003513E0);

    return 1;
}
