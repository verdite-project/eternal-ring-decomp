#include "types.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "sdk/eeregs.h"
#include "sdk/stdio.h"

static Uint128 vif1_store_end = 0x06000000;

static inline void GsStore_ResetInline(void) {
    *GS_CSR = 0x100;
    *GS_BUSDIR = 0;
    *GIF_CTRL = 1;
    *VIF1_FBRST = 1;
}

int sceGsExecStoreImage(void *pkt, void *img) {
    sceGsStoreImage *transfer = pkt;
    Uint128 done;
    union {
        Uint128 quad;
        unsigned char bytes[sizeof(Uint128)];
    } tail;
    int width;
    int height;
    int format;
    int tail_bytes = 0;
    int fifo_qwords = 0;
    int dma_qwords = 0;
    int discard_qwords = 0;
    int rows;
    int bytes;
    int transfer_qwords;
    int i;
    unsigned int timeout = 0;
    unsigned long imr;

    width = transfer->trxreg & 0xFFF;
    height = ((unsigned long long)transfer->trxreg >> 32) & 0xFFF;
    format = ((unsigned long long)transfer->bitbltbuf >> 24) & 0x3F;
    rows = 0;
    switch (format) {
    case 0x0:
    case 0x30:
        bytes = width * height * 4;
        fifo_qwords = (bytes >> 4) & 7;
        tail_bytes = bytes & 15;
        dma_qwords = (bytes >> 4) & 0xFFFFFFF8;
        if (tail_bytes == 0) {
            rows = height;
            discard_qwords = 0;
        } else {
            rows = (height + 3) & ~3;
            transfer_qwords = (width * rows) >> 2;
            discard_qwords = transfer_qwords - dma_qwords - fifo_qwords - 1;
        }

        break;
    case 0x1:
    case 0x31:
        bytes = width * height * 3;
        fifo_qwords = (bytes >> 4) & 7;
        tail_bytes = bytes & 15;
        dma_qwords = (bytes >> 4) & 0xFFFFFFF8;
        if (tail_bytes == 0) {
            rows = height;
            discard_qwords = 0;
        } else {
            rows = (height + 15) & ~15;
            transfer_qwords = (width * rows * 3) >> 4;
            discard_qwords = transfer_qwords - dma_qwords - fifo_qwords - 1;
        }

        break;
    case 0x2:
    case 0xA:
    case 0x32:
    case 0x3A:
        bytes = width * height * 2;
        fifo_qwords = (bytes >> 4) & 7;
        tail_bytes = bytes & 15;
        dma_qwords = (bytes >> 4) & 0xFFFFFFF8;
        if (tail_bytes == 0) {
            rows = height;
            discard_qwords = 0;
        } else {
            rows = (height + 7) & 0xFFFFFFF8;
            transfer_qwords = (width * rows) >> 3;
            discard_qwords = transfer_qwords - dma_qwords - fifo_qwords - 1;
        }

        break;
    case 0x13:
    case 0x1B:
        bytes = width * height;
        fifo_qwords = (bytes >> 4) & 7;
        tail_bytes = bytes & 15;
        dma_qwords = (bytes >> 4) & 0xFFFFFFF8;
        if (tail_bytes == 0) {
            rows = height;
            discard_qwords = 0;
        } else {
            rows = (height + 7) & 0xFFFFFFF8;
            transfer_qwords = (width * rows) >> 4;
            discard_qwords = transfer_qwords - dma_qwords - fifo_qwords - 1;
        }

        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        bytes = width * height >> 1;
        fifo_qwords = (bytes >> 4) & 7;
        tail_bytes = bytes & 15;
        dma_qwords = (bytes >> 4) & 0xFFFFFFF8;
        if (tail_bytes == 0) {
            rows = height;
            discard_qwords = 0;
        } else {
            rows = (height + 7) & 0xFFFFFFF8;
            transfer_qwords = (width * rows) >> 5;
            discard_qwords = transfer_qwords - dma_qwords - fifo_qwords - 1;
        }

        break;
    }

    if (tail_bytes) {
        long long *size = (long long *)((uptr)&transfer->trxreg | EE_UNCACHED_ALIAS);

        *size = (int)(transfer->trxreg & 0xFFF) | ((long long)rows << 32);
    }

    while (*D1_CHCR & D_CHCR_STR) {
        if (timeout++ > 0x1000000) {
            printf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");

            return -1;
        }
    }

    imr = GsPutIMR(GsGetIMR() | 0x200);
    *GS_CSR = GS_CSR_FINISH;
    *D1_QWC = sizeof(*transfer) / sizeof(Uint128);
    if (((uptr)transfer & EE_SPR_BASE) == EE_SPR_BASE) {
        *D1_MADR = ((uptr)transfer & EE_PHYSICAL_ADDRESS_MASK) | D_MADR_SPR;
    } else {
        *D1_MADR = (uptr)transfer & EE_PHYSICAL_ADDRESS_MASK;
    }

    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    while (*D1_CHCR & D_CHCR_STR) {
        if (timeout++ > 0x1000000) {
            printf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");

            return -1;
        }
    }

    while (!(*GS_CSR & GS_CSR_FINISH)) {
        if (timeout++ > 0x1000000) {
            printf("sceGsExecStoreImage: GS does not terminate\r\n");
            *(volatile Uint128 *)VIF1_FIFO = vif1_store_end;

            return -1;
        }
    }

    *VIF1_STAT = 0x800000;
    *GS_BUSDIR = 1;
    if (dma_qwords) {
        *D1_QWC = dma_qwords;
        if (((uptr)img & EE_SPR_BASE) == EE_SPR_BASE) {
            *D1_MADR = ((uptr)img & EE_PHYSICAL_ADDRESS_MASK) | D_MADR_SPR;
        } else {
            *D1_MADR = (uptr)img & EE_PHYSICAL_ADDRESS_MASK;
        }

        *D1_CHCR = D_CHCR_STR;
        while (*D1_CHCR & D_CHCR_STR) {
            if (timeout++ > 0x1000000) {
                printf("sceGsExecStoreImage: DMA Ch.1 (GS->MEM) does not terminate\r\n");
                GsStore_ResetInline();

                return -1;
            }
        }
    }

    for (i = 0; i < fifo_qwords; i++) {
        while ((*VIF1_STAT & 0x1F000000) == 0) {
            if (timeout++ > 0x1000000) {
                printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                GsStore_ResetInline();

                return -1;
            }
        }

        ((Uint128 *)img)[dma_qwords + i] = *(volatile Uint128 *)VIF1_FIFO;
    }

    if (tail_bytes) {
        while ((*VIF1_STAT & 0x1F000000) == 0) {
            if (timeout++ > 0x1000000) {
                printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                GsStore_ResetInline();

                return -1;
            }
        }

        tail.quad = *(volatile Uint128 *)VIF1_FIFO;
        for (i = 0; i < tail_bytes; i++) {
            ((unsigned char *)((Uint128 *)img + (dma_qwords + fifo_qwords)))[i] = tail.bytes[i];
        }

        for (i = 0; i < discard_qwords; i++) {
            while ((*VIF1_STAT & 0x1F000000) == 0) {
                if (timeout++ > 0x1000000) {
                    printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                    GsStore_ResetInline();

                    return -1;
                }
            }

            tail.quad = *(volatile Uint128 *)VIF1_FIFO;
        }
    }

    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    GsPutIMR(imr);
    done = vif1_store_end;
    *GS_CSR = GS_CSR_FINISH;
    *(volatile Uint128 *)VIF1_FIFO = done;

    return 0;
}
