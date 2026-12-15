#include "sdk/eekernel.h"
#include "sdk/libpad.h"

PadDmaArea *scePadGetDmaStr(int port, int slot) {
    PadDmaArea *dma = pad_slots[port][slot].dma_area;
    int index;

    SyncDCache(dma, dma + 2);
    index = dma[0].frame < dma[1].frame;

    return dma + index;
}
