/* libpad.a: scePadSetVrefParam (0x001D70A0..0x001D7168). */
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

extern int scePadSetReqState(int port, int slot, int state);

struct PadVrefParam12 {
    unsigned char data[12];
};

extern sceSifRpcClientData scePadClient[2];
extern int scePadRpcBuf[32];

int scePadSetVrefParam(int port, int slot, void *param) {
    scePadRpcBuf[0] = 0xB;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    *(struct PadVrefParam12 *)&scePadRpcBuf[3] = *(struct PadVrefParam12 *)param;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    if (scePadRpcBuf[7] == 1) {
        scePadSetReqState(port, slot, 2);
    }

    return scePadRpcBuf[7];
}
