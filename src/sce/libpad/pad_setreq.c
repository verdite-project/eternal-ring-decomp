#include "sdk/libpad.h"

int scePadSetReqState(int port, int slot, int state) {
    PadDmaArea *dma = pad_slots[port][slot].dma_area;
    int index;

    sceSifWriteBackDCache(dma, 2 * sizeof(PadDmaArea));
    index = dma[0].frame < dma[1].frame;
    dma += index;
    dma->req_state = state;

    return 1;
}

int scePadGetReqState(int port, int slot) {
    PadDmaArea *dma = pad_slots[port][slot].dma_area;
    int index;

    sceSifWriteBackDCache(dma, 2 * sizeof(PadDmaArea));
    index = dma[0].frame < dma[1].frame;
    dma += index;

    return dma->req_state;
}
