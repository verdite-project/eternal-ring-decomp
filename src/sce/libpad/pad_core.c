#include "sdk/stdio.h"
#include "sdk/string.h"
#include "sdk/libpad.h"

int scePadPortOpen(int port, int slot, void *addr) {
    int ret;
    int i;
    PadDmaArea *p;

    if (((unsigned int)addr & 0x3F) != 0) {
        printf(D_00357398, addr);

        return 0;
    }

    p = addr;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->req_state = 2;
        p->unk_67 = 0;
        memset(p->data, 0xFF, sizeof(p->data));
        p->size = 0;
        p++;
    }

    scePadRpcBuf[0] = 1;
    scePadRpcBuf[1] = port;
    scePadRpcBuf[2] = slot;
    scePadRpcBuf[4] = (int)addr;
    ret = sceSifCallRpc(&scePadClient[0], 1, 0, scePadRpcBuf, 0x80, scePadRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    pad_slots[port][slot].stat = 1;
    pad_slots[port][slot].dma_area = addr;
    pad_slots[port][slot].iop_buf = (unsigned int)scePadRpcBuf[5];
    pad_slots[port][slot].cmd_buf[0] = 0;

    return scePadRpcBuf[3];
}
