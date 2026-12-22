#include "sdk/libpad.h"
/* libpad.a: scePadPortClose (0x001D6688..0x001D6700). */
#include "sdk/sifrpc.h"

int scePadPortClose(int port, int slot) {
    scePadRpcBuf[0] = 0xE;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    scePadRpcBuf[4] = 1;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
