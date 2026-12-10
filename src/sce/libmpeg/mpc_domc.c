#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern MCState _mbcont;
extern void *D_003514F8;

void _doMC(int recIdx) {
    int i;

    if (_mbcont.rec[recIdx].busy != 0) {
        for (i = 0; i < _mbcont.rec[recIdx].count; i++) {
            ((void (*)(MCRefDesc *))_mbcont.rec[recIdx].lumaFn[i])(&_mbcont.rec[recIdx].luma[i]);
            ((void (*)(MCRefDesc *))_mbcont.rec[recIdx].chromaFn[i])(
                    &_mbcont.rec[recIdx].chroma[i]);
        }
    }

    if (_mbcont.rec[recIdx].intra != 0 && _mbcont.rec[recIdx].skip != 0) {
        _Error("intra && skip MB");
    }

    if (_mbcont.rec[recIdx].intra != 0) {
        _copyRefImage((int *)_mbcont.rec[recIdx].dst, (int *)_mbcont.rec[recIdx].ipuBuf);
    } else if (_mbcont.rec[recIdx].skip != 0) {
        _copyRefImage((int *)_mbcont.rec[recIdx].dst, (int *)D_003514F8);
    } else {
        _copyAddRefImage((int *)_mbcont.rec[recIdx].dst, (int *)D_003514F8,
                (int *)_mbcont.rec[recIdx].ipuBuf);
    }
}
