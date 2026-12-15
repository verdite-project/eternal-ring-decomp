#include "types.h"
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern MCState _mbcont;
extern unsigned int D_003514F4;

int _motionComp0(int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2],
        int mv_field_sel[2][2], int *dmvector) {
    int col = mba % _widthMB;
    int row = mba / _widthMB;
    int x = col * 16;
    int y = row * 16;
    int intra = mb_type & 1;
    int *image;
    u64 *tag;
    int i;
    int count;

    if (intra) {
        while (((unsigned int)*D9_CHCR >> 8) & 1) {
        }

        _mbcont.rec[_mbcont.cur].busy = 0;
    } else {
        if (motion_type < 1 || motion_type > 3) {
            _Error1("Invalid modion type -- ignored(%d)", motion_type);
            _isError = 1;

            return 0;
        }

        _getAllRefs(x, y, mb_type, motion_type, PMV, mv_field_sel, dmvector);
        while (((unsigned int)*D9_CHCR >> 8) & 1) {
        }

        count = _mbcont.rec[_mbcont.cur].count;
        tag = (u64 *)((D_003514F4 & 0x0FFFFFFF) | EE_UNCACHED_ALIAS);
        for (i = 0; i < count; i++) {
            unsigned int first = (unsigned int)_mbcont.rec[_mbcont.cur].srcAddr[0][i] & 0x0FFFFFFF;
            unsigned int second = (unsigned int)_mbcont.rec[_mbcont.cur].srcAddr[1][i] & 0x0FFFFFFF;
            int kind = i == count - 1 ? 0 : 3;

            tag[0] = ((u64)first << 32) | 0x30000030;
            tag[2] = ((u64)second << 32) | ((u64)kind << 28) | 0x30;
            tag += 4;
        }

        /* Draft gap. Retail issues sync here before handing the tags to DMA. */
        *D9_SADR = _mbcont.rec[_mbcont.cur].refBuf;
        *D9_TADR = D_003514F4;
        *D9_QWC = 0;
        *D9_CHCR = 0x105;
        _mbcont.rec[_mbcont.cur].busy = 1;
    }

    if (inc == 1 && (mb_type & 2)) {
        _mbcont.rec[_mbcont.cur].coded = 1;
    } else {
        _mbcont.rec[_mbcont.cur].coded = 0;
    }

    _mbcont.rec[_mbcont.cur].intra = intra;
    if (_picture_structure == 3) {
        _mbcont.rec[_mbcont.cur].dst = (void *)(_curFrame[0] + (col * _curFrame[4] + row) * 384);
    } else {
        image = _picture_structure == 2 ? _curBot : _curTop;
        _mbcont.rec[_mbcont.cur].dst = (void *)(image[0] + (col * image[4] + row) * 384);
    }

    return 1;
}
