#include "sdk/libpad.h"

int scePadGetState(int port, int slot) {
    PadDmaArea *dma = pad_slots[port][slot].dma_area;
    unsigned char *base = (unsigned char *)dma;
    int index;

    sceSifWriteBackDCache(dma, 2 * sizeof(PadDmaArea));
    index = dma[0].frame < dma[1].frame;
    /* The byte stride keeps the buffer base first in both state reads. */
    if (((PadDmaArea *)(base + (index << 7)))->state == 6 && scePadGetReqState(port, slot) == 2) {
        return 5;
    }

    return ((PadDmaArea *)(base + (index << 7)))->state;
}
