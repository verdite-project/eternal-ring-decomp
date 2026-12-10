/* libpad.a: scePadInit2 (0x001D6418..0x001D64B0). */
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

typedef struct {
    int stat;
    int mode;
    int lock;
    int pad0C[21];
} PadSlotWork;

extern sceSifRpcClientData scePadClient[2];
extern PadSlotWork D_01B76950[2][8];
extern int scePadRpcBuf[32];

int scePadInit2(int mode) {
    int i;

    for (i = 0; i < 8; i++) {
        D_01B76950[0][i].stat = 0;
        D_01B76950[0][i].lock = 0;
        D_01B76950[0][i].mode = 0;
        D_01B76950[1][i].stat = 0;
        D_01B76950[1][i].lock = 0;
        D_01B76950[1][i].mode = 0;
    }

    scePadRpcBuf[0] = 0x10;
    if (sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }

    return scePadRpcBuf[3];
}
