#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

typedef struct {
    int pad00[3];
    int dmaArea;
    char rest[0x60 - 16];
} PadSlot16;

extern sceSifRpcClientData scePadClient[2];
extern PadSlot16 scePadSlot[2][8];
extern int scePadInited;
extern int scePadRpcBuf[32];
extern char *scePadStateStr[8];
extern char *scePadReqStr[3];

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
