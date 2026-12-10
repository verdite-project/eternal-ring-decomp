/* libpad.a: scePadSetMainMode, scePadSetActDirect, scePadSetActAlign (0x001D6CF8..0x001D6F10). */
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

extern int scePadSetReqState(int port, int slot, int state);

extern sceSifRpcClientData scePadClient[2];
extern int scePadRpcBuf[32];

int scePadSetMainMode(int port, int slot, int mode, int option) {
    int ret;

    scePadRpcBuf[0] = 6;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    scePadRpcBuf[3] = mode;
    scePadRpcBuf[4] = option;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    if (scePadRpcBuf[5] == 1) {
        scePadSetReqState(port, slot, 2);
    }

    return scePadRpcBuf[5];
}

int scePadSetActDirect(int port, int slot, unsigned char *act) {
    int i;
    int *buf = scePadRpcBuf;
    unsigned char *dst;

    buf[0] = 7;
    buf[2] = slot;
    buf[1] = port;
    dst = (unsigned char *)(buf + 3);
    for (i = 0; i < 6; i++) {
        dst[i] = act[i];
    }

    if (sceSifCallRpc(&scePadClient[0], 1, 0, buf, 0x80, buf, 0x80, 0, 0) < 0) {
        return 0;
    }

    return buf[5];
}

int scePadSetActAlign(int port, int slot, char *act) {
    int i;
    int *buf = scePadRpcBuf;
    char *dst;

    buf[0] = 8;
    buf[1] = port;
    buf[2] = slot;
    dst = (char *)(buf + 3);
    for (i = 0; i < 6; i++) {
        dst[i] = act[i];
    }

    if (sceSifCallRpc(&scePadClient[0], 1, 0, buf, 0x80, buf, 0x80, 0, 0) < 0) {
        return 0;
    }

    if (buf[5] == 1) {
        scePadSetReqState(port, slot, 2);
    }

    return buf[5];
}
