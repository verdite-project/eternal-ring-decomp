#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"

int _ch3dmaCSC(int channel) {
    (void)channel;
    *D_STAT = 8;
    if (*D3_QWC != 0 || (*D3_CHCR & 0x100) != 0) {
        csc_handler_error = 1;

        return 0;
    }

    if (csc_transfer.count == 0) {
        *D3_MADR = csc_transfer.addr;
        *D3_QWC = csc_transfer.qwc;
        *D3_CHCR = 0x100;
        *IPU_CMD = 0x70000000 | csc_transfer.blocks;
    }

    csc_transfer.count++;
    __asm__ volatile("sync\n\tei");

    return 0;
}

void _doCSC2(int addr, int n) {
    MpegCallbackData msg;
    int last = 1023;
    int first = n - last;
    int handler;
    int qwc = first << 6;

    csc_transfer.count = 0;
    csc_handler_error = 0;
    csc_transfer.addr = (addr + (first << 10)) & 0x0FFFFFFF;
    csc_transfer.qwc = last << 6;
    csc_transfer.blocks = last;
    while (*IPU_CTRL < 0) {
    }

    handler = AddDmacHandler(3, _ch3dmaCSC, 0);
    *D_STAT = 8;
    EnableDmac(3);
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
    *IPU_CMD = 0x70000000 | first;
    msg.type = 4;
    _dispatchMpegCallback(_theSceMpeg, msg.words);
    while (csc_transfer.count < 2) {
    }

    if (csc_handler_error) {
        _Error("CSC handler error\n");
    }

    while (*IPU_CTRL < 0) {
    }

    DisableDmac(3);
    RemoveDmacHandler(3, handler);
}

void _csc_storeRefImage(int *image) {
    MpegCallbackData msg;
    MpegSys *sys = _theSceMpeg->sys;
    int blocks = image[3] * image[4];

    msg.type = 2;
    _dispatchMpegCallback(_theSceMpeg, msg.words);
    if (*IPU_CTRL & 0x4000) {
        *IPU_CTRL = 0x40000000;
    }

    while (*IPU_CTRL < 0) {
    }

    _sendIpuCommand(0);
    while (*IPU_CTRL < 0) {
    }

    *D4_MADR = image[0] & EE_PHYSICAL_ADDRESS_MASK;
    *D4_QWC = blocks * 24;
    *D4_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    if (blocks < 1024) {
        _doCSC(sys->imageBuff, blocks);
    } else {
        _doCSC2(sys->imageBuff, blocks);
    }

    msg.type = 3;
    _dispatchMpegCallback(_theSceMpeg, msg.words);
}
