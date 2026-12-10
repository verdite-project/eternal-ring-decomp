/* Synchronous EE-to-IOP SIF DMA transfer for movie PCM audio (sendToIOP). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "game/gfx.h"

int Movie_SendToIop(void *dest, void *src, int size) {
    sceSifDmaData dma;
    int dma_id;

    if (size <= 0) {
        return 0;
    }

    dma.src = (u32)src;
    dma.dest = (u32)dest;
    dma.size = size;
    dma.u.attr = 0;
    FlushCache(0);
    dma_id = sceSifSetDma(&dma, 1);
    do {
    } while (sceSifDmaStat(dma_id) >= 0);

    return size;
}
