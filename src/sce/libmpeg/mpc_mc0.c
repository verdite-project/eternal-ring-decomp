#include "include_asm.h"
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern MCState _mbcont;
/* the prediction buffer the copy routines write */
extern int D_003514F8;

/* the luma (_rix_*) and chroma (_ri0_*) copy routines, by averaging and half-pel bits */
extern void (*D_00351E08[8])();
extern void (*D_00351E28[8])();
INCLUDE_ASM(_motionComp0);
INCLUDE_ASM(_getAllRefs);

/* Appends one reference block to the current macroblock record: its luma and
 * chroma copy descriptors, the two source addresses and the two copy routines.
 * fld is 1 when the reference is read field by field out of a frame buffer,
 * which doubles every vertical step and halves every vertical extent. */
void _getRef0(int *img, int lineOff, int predIdx, int yoff, int h, int x, int y, int mvx, int mvy,
        int fld, int avg) {
    int dst = D_003514F8;
    int lumaCmd, chromaCmd;
    int cmvx, cmvy, cpx, cpy, cyoff, ch;
    int base, idx, lrow, lrow2, cbase, crow, crow2;
    int ix, rx, ry, px, py, fy, blk, t, xh, yh;
    int n = _mbcont.rec[_mbcont.cur].count;
    MCRefDesc *luma = &_mbcont.rec[_mbcont.cur].luma[n];
    MCRefDesc *chroma = &_mbcont.rec[_mbcont.cur].chroma[n];

    ix = mvx >> 1;
    rx = ix + x;
    if (fld) {
        ry = (mvy >> 1) * 2 + lineOff + yoff + y;
    } else {
        ry = (mvy >> 1) + lineOff + yoff + y;
    }

    px = rx >> 4;
    py = ry >> 4;
    blk = px * img[0x10 / 4] + py;
    fy = ry - py * 16;
    xh = mvx & 1;
    yh = mvy & 1;
    luma->xoff = rx - px * 16;
    luma->dst = (void *)(dst + (predIdx + yoff) * 32);
    if (yh) {
        if (fy + (h << fld) >= 16) {
            t = (16 >> fld) - (fy >> fld) - 1;
            luma->rows0 = t;
            luma->rows1 = h - t;
        } else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    } else {
        if (fy + (h << fld) >= 17) {
            t = (16 >> fld) - (fy >> fld);
            luma->rows0 = t;
            luma->rows1 = h - t;
        } else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    }

    base = _mbcont.rec[_mbcont.cur].refBuf + n * 0x600;
    lrow = fy * 16;
    luma->src0 = (void *)(base + lrow);
    lrow2 = lrow + 0x300;
    luma->src1 = (void *)(base + lrow2);
    luma->stride = 16 << fld;
    lumaCmd = (avg << 2) | (xh << 1) | yh;
    cmvx = mvx / 2;
    cmvy = mvy / 2;
    rx = (cmvx >> 1) + (x >> 1);
    cyoff = yoff >> 1;
    ch = h >> 1;
    if (fld) {
        ry = (cmvy >> 1) * 2 + lineOff + cyoff + (y >> 1);
    } else {
        ry = (cmvy >> 1) + lineOff + cyoff + (y >> 1);
    }

    cpx = rx >> 3;
    cpy = ry >> 3;
    fy = ry - cpy * 8;
    xh = cmvx & 1;
    yh = cmvy & 1;
    chroma->xoff = rx - cpx * 8;
    chroma->dst = (void *)(dst + 0x200 + (predIdx + cyoff) * 16);
    if (yh) {
        if (fy + (ch << fld) >= 8) {
            t = (8 >> fld) - (fy >> fld) - 1;
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        } else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    } else {
        if (fy + (ch << fld) >= 9) {
            t = (8 >> fld) - (fy >> fld);
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        } else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    }

    cbase = ((cpx - px) * 2 + (cpy - py)) * 0x180 + base;
    crow = fy * 8 + 0x100;
    crow2 = fy * 8 + 0x400;
    chroma->src0 = (void *)(cbase + crow);
    chroma->src1 = (void *)(cbase + crow2);
    chroma->stride = 8 << fld;
    chromaCmd = (avg << 2) | (xh << 1) | yh;
    idx = _mbcont.cur;
    _mbcont.rec[idx].srcAddr[0][n] = (void *)(img[0] + blk * 0x180);
    _mbcont.rec[idx].srcAddr[1][n] = (void *)(img[0] + (blk + img[0x10 / 4]) * 0x180);
    _mbcont.rec[idx].lumaFn[n] = D_00351E08[lumaCmd];
    _mbcont.rec[idx].chromaFn[n] = D_00351E28[chromaCmd];
    _mbcont.rec[idx].count += 1;
}
