#include "sdk/sifrpc.h"
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

int scePadGetPortMax(void) {
    int ret;

    scePadRpcBuf[0] = 0xC;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}

int scePadGetSlotMax(int port) {
    int ret;

    scePadRpcBuf[0] = 0xD;
    scePadRpcBuf[1] = port;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
