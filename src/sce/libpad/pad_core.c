/* libpad.a: scePadPortOpen (0x001D6530..0x001D6688). */
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "sdk/sifrpc.h"
#include "sdk/libpad.h"

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    int stat;
    int mode;
    int lock;
    void *dmaArea;
    unsigned int iopBuf;
    int pad14[3];
    u_long128 cmdBuf[4];
} PadSlotWork;

extern sceSifRpcClientData scePadClient[2];
extern PadSlotWork D_01B76950[2][8];
extern int scePadRpcBuf[32];
extern const char D_00357398[];

int scePadPortOpen(int port, int slot, void *addr) {
    int ret;
    int i;
    char *p;

    if (((unsigned int)addr & 0x3F) != 0) {
        printf(D_00357398, addr);

        return 0;
    }

    p = (char *)addr;
    for (i = 0; i < 2; i++) {
        *(int *)(p + 0x58) = 0;
        p[0x70] = 5;
        p[0x71] = 2;
        p[0x67] = 0;
        memset(p, 0xFF, 0x20);
        *(int *)(p + 0x60) = 0;
        p += 0x80;
    }

    scePadRpcBuf[0] = 1;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    scePadRpcBuf[4] = (int)addr;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    D_01B76950[port][slot].stat = 1;
    D_01B76950[port][slot].dmaArea = addr;
    D_01B76950[port][slot].iopBuf = (unsigned int)scePadRpcBuf[5];
    D_01B76950[port][slot].cmdBuf[0] = 0;

    return scePadRpcBuf[3];
}
