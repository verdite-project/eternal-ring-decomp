#include "sdk/sifrpc.h"
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

int scePadGetModVersion(void) {
    int ret;

    scePadRpcBuf[0] = 0x12;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
