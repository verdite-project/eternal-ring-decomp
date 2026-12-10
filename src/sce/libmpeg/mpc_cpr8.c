#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

/* Copies a decoded picture to the output buffer through the scratchpad:
 * each macroblock row goes in by DMA channel 9 and out by channel 8. */
void _cpr8(int *im) {
    int sstride;
    int n;
    int j;
    MpegSys *r = _theSceMpeg->sys;
    int dstride;
    int src = im[0] & 0x0FFFFFFF;
    int qwc;
    int e;
    int dst = r->imageBuff & 0x0FFFFFFF;
    int i;

    if (_picture_structure == 3 || r->buffHeight == 0) {
        e = r->buffHeight;
        sstride = im[0x10 / 4] * 0x180;
        qwc = sstride >> 4;
        if (e != 0) {
            dstride = (e >> 4) * 0x180;
        } else {
            dstride = sstride;
        }

        n = 1;
    } else {
        e = r->buffHeight;
        sstride = (im[0x10 / 4] >> 1) * 0x180;
        qwc = sstride >> 4;
        dstride = (e >> 4) * 0xC0;
        n = 2;
    }

    for (j = 0; j < n; j++) {
        int d = dst;

        for (i = 0; i < im[0xC / 4]; i++) {
            *D9_SADR = 0;
            *D9_MADR = src;
            *D9_QWC = qwc;
            *D9_CHCR = 0x101;
            while (*D9_CHCR & 0x100) {
            }

            *D8_SADR = 0;
            *D8_MADR = d;
            *D8_QWC = qwc;
            *D8_CHCR = 0x100;
            while (*D8_CHCR & 0x100) {
            }

            while (*D8_QWC != 0) {
            }

            d += dstride;
            src += sstride;
        }

        dst += r->buffSize * 0xC0;
    }
}
