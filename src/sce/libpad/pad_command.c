#include "sdk/libpad.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

void func_001D6280(int port, int slot) {
    sceSifDmaData dma[16]; /* Retail reserves a full DMA list even for one transfer. */
    PadSlotWork *work = &pad_slots[port][slot];
    unsigned int sequence;

    dma[0].dest = pad_slots[port][slot].iop_buf;
    dma[0].src = (unsigned int)work->cmd_buf;
    memcpy(&sequence, work->cmd_buf, sizeof(sequence));
    sequence++;
    memcpy(work->cmd_buf, &sequence, sizeof(sequence));
    dma[0].size = 5 * sizeof(int);
    dma[0].u.attr = 0;
    if (sceSifSetDma(dma, 1) == 0) {
        printf("libpad: sceSifSetDma faild\n");
    }
}
