/* libpad.a: scePadSetButtonInfo (0x001D6F80..0x001D7030). */
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

extern int scePadSetReqState(int port, int slot, int state);

extern sceSifRpcClientData scePadClient[2];
extern int scePadRpcBuf[32];

int scePadSetButtonInfo(int port, int slot, int mask) {
    scePadRpcBuf[0] = 0xA;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    scePadRpcBuf[3] = mask;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    if (scePadRpcBuf[4] == 1) {
        scePadSetReqState(port, slot, 2);
    }

    return scePadRpcBuf[4];
}
