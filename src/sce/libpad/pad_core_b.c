#include "sdk/libpad.h"
#include "sdk/string.h"

int scePadGetFrameCount(int port, int slot) {
    return scePadGetDmaStr(port, slot)->frame;
}

int scePadRead(int port, int slot, void *data) {
    PadDmaArea *dma = pad_slots[port][slot].dma_area;
    int index;
    uptr size_base;
    int *size;

    sceSifWriteBackDCache(dma, 2 * sizeof(PadDmaArea));
    index = dma[0].frame < dma[1].frame;
    /* Keep the size address independent of the data pointer across memcpy. */
    size_base = (uptr)&dma[0].size;
    size = (int *)(size_base + index * sizeof(PadDmaArea));
    memcpy(data, dma[index].data, *size);

    return *size;
}
