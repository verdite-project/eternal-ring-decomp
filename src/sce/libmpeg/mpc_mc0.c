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

void _getAllRefs(int x, int y, int mbflags, int motion_type, int PMV[2][2][2],
        int mv_field_sel[2][2], int *dmvector) {
    int field = 1;
    int average = 0;
    int delta[4];
    int *images[2][2];
    int bottom;
    int current;

    _mbcont.rec[_mbcont.cur].count = 0;
    if ((mbflags & 8) || _picture_coding_type == 2) {
        if (_picture_structure == 3) {
            if (motion_type == 2 || !(mbflags & 8)) {
                _getRef0(_forwFrame, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == 1) {
                _getRef0(_forwFrame, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0],
                        PMV[0][0][1] >> 1, field, 0);
                _getRef0(_forwFrame, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0],
                        PMV[1][0][1] >> 1, field, 0);
            } else if (motion_type == 3) {
                _dualPrimeVector(delta, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(_forwFrame, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, field, 0);
                _getRef0(_forwFrame, 1, 0, 0, 8, x, y, delta[0], delta[1], field, 1);
                _getRef0(_forwFrame, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, field, 0);
                _getRef0(_forwFrame, 0, 1, 0, 8, x, y, delta[2], delta[3], field, 1);
            } else {
                _Error1("(a) invalid motion_type(%d)-0", motion_type);
            }
        } else {
            int predictive_type;

            field = 0;
            images[0][0] = _forwTop;
            images[0][1] = _forwBot;
            images[1][0] = _backTop;
            images[1][1] = _backBot;
            bottom = _picture_structure == 2;
            /* A separate type value keeps the comparison ahead of clearing the index. */
            predictive_type = 2;
            current = _picture_coding_type == predictive_type && _isSecondField &&
                      bottom != mv_field_sel[0][0];
            if (motion_type == 1 || !(mbflags & 8)) {
                _getRef0(images[current][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0],
                        PMV[0][0][1], field, 0);
            } else if (motion_type == 2) {
                _getRef0(images[current][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0],
                        PMV[0][0][1], field, 0);
                current =
                        _picture_coding_type == 2 && _isSecondField && bottom != mv_field_sel[1][0];
                _getRef0(images[current][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0],
                        PMV[1][0][1], field, 0);
            } else if (motion_type == 3) {
                if (_isSecondField) {
                    current = 1;
                } else {
                    current = 0;
                }

                _dualPrimeVector(delta, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(
                        images[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], field, 0);
                _getRef0(images[current][!bottom], 0, 0, 0, 16, x, y, delta[0], delta[1], field, 1);
            } else {
                _Error1("(b) invalid motion_type(%d)-1", motion_type);
            }
        }

        average = 1;
    }

    if (mbflags & 4) {
        if (_picture_structure == 3) {
            field = 1;
            if (motion_type == 2) {
                _getRef0(_backFrame, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
            } else {
                _getRef0(_backFrame, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0],
                        PMV[0][1][1] >> 1, field, average);
                _getRef0(_backFrame, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0],
                        PMV[1][1][1] >> 1, field, average);
            }
        } else {
            field = 0;
            if (motion_type == 1) {
                _getRef0(mv_field_sel[0][1] ? _backBot : _backTop, 0, 0, 0, 16, x, y, PMV[0][1][0],
                        PMV[0][1][1], field, average);
            } else if (motion_type == 2) {
                _getRef0(mv_field_sel[0][1] ? _backBot : _backTop, 0, 0, 0, 8, x, y, PMV[0][1][0],
                        PMV[0][1][1], field, average);
                _getRef0(mv_field_sel[1][1] ? _backBot : _backTop, 0, 0, 8, 8, x, y, PMV[1][1][0],
                        PMV[1][1][1], field, average);
            } else {
                _Error1("(c) invalid motion_type(%d)-2", motion_type);
            }
        }
    }
}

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
