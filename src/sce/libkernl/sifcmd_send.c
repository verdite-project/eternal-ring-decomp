#include "types.h"
#include "sdk/sifcmd.h"

int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size) {
    sceSifDmaData dma[2];
    SifCmdHeader *header;
    int count;

    if (pktsize - sizeof(SifCmdHeader) > 96) {
        return 0;
    }

    header = pkt;
    count = 0;
    if (size > 0) {
        header->dsize = size;
        dma[count].src = (unsigned int)(uptr)src;
        dma[count].dest = (unsigned int)(uptr)dest;
        header->dest = dma[count].dest;
        dma[count].size = size;
        dma[count].u.attr = 0;
        count++;
        if (mode & 4) {
            sceSifWriteBackDCache(src, size);
        }
    } else {
        header->dsize = 0;
        header->dest = 0;
    }

    dma[count].src = (unsigned int)(uptr)pkt;
    dma[count].dest = sceSifCmdData.iopbuf;
    header->psize = pktsize;
    header->cid = cid;
    dma[count].size = pktsize;
    dma[count].u.attr = 0x44;
    count++;
    sceSifWriteBackDCache(pkt, pktsize);
    if (mode & 1) {
        return isceSifSetDma(dma, count);
    }

    return sceSifSetDma(dma, count);
}

unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size) {
    return _sceSifSendCmd(cid, 0, pkt, pktsize, src, dest, size);
}

unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size) {
    return _sceSifSendCmd(cid, 1, pkt, pktsize, src, dest, size);
}
