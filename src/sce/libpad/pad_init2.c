#include "sdk/libpad.h"

int scePadInit2(int mode) {
    int i;

    (void)mode;
    for (i = 0; i < 8; i++) {
        pad_slots[0][i].stat = 0;
        pad_slots[0][i].lock = 0;
        pad_slots[0][i].mode = 0;
        pad_slots[1][i].stat = 0;
        pad_slots[1][i].lock = 0;
        pad_slots[1][i].mode = 0;
    }

    scePadRpcBuf[0] = 0x10;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
