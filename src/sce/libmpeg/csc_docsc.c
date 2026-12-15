#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

void _doCSC(int addr, int n) {
    MpegCallbackData msg;
    int a = addr;
    int qwc = n << 6;

    while (*IPU_CTRL < 0) {
    }

    *D3_MADR = a & 0x0FFFFFFF;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
    _sendIpuCommand(0x70000000 | n);
    msg.type = 4;
    _dispatchMpegCallback(_theSceMpeg, msg.words);
    while ((*(volatile unsigned int *)D3_CHCR >> 8) & 1) {
    }

    while (*IPU_CTRL < 0) {
    }
}
