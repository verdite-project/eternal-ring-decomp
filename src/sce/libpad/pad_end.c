#include "sdk/sifrpc.h"
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

int scePadEnd(void) {
    int ret;
    int val;

    scePadRpcBuf[0] = 0xF;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    val = scePadRpcBuf[3];
    if (val == 1) {
        scePadInited = 0;
    }

    return val;
}
