/* Audio DMA and completion callback. */
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"

int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int wait) {
    int id;

    sceSdrDma[0].src = src;
    sceSdrDma[0].dest = dest;
    sceSdrDma[0].size = size;
    sceSdrDma[0].u.attr = 0;
    id = sceSifSetDma(sceSdrDma, 1);
    if (wait == 1) {
        while (sceSifDmaStat(id) >= 0) {
        }
    }

    return id != 0 ? 0 : -1;
}

void sceSdRemoteSetEndFunc(sceSifEndFunc fn) {
    sceSdrEndFunc = fn;
}
