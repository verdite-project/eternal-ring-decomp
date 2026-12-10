/* libpad.a: scePadGetConnection (0x001D7238). */
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

extern sceSifRpcClientData scePadClient[2];
extern int scePadRpcBuf[32];

int scePadGetConnection(int port, int slot) {
    scePadRpcBuf[0] = 0x11;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
