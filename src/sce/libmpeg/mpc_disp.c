#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;
extern unsigned int mpcShowCount[16];

void _dispRefImage(int *img, int frame) {
    MpegSys *r = _theSceMpeg->sys;

    _getPtsDtsFlags(img, &_theSceMpeg->pts, &_theSceMpeg->dts, &_theSceMpeg->flags);
    r->lastPts = _theSceMpeg->pts;
    r->lastShow = mpcShowCount[(int)(_theSceMpeg->flags >> 5) & 0xF];
    r->dispWidth = img[0x5C / 4];
    r->dispHeight = img[0x60 / 4];
    r->centerOffX[0] = img[0x44 / 4];
    r->centerOffX[1] = img[0x48 / 4];
    r->centerOffX[2] = img[0x4C / 4];
    r->centerOffY[0] = img[0x50 / 4];
    r->centerOffY[1] = img[0x54 / 4];
    r->centerOffY[2] = img[0x58 / 4];
    if (_isOutSizeOK(img) != 0 && img[0x28 / 4] == 1) {
        if (r->csc != 0) {
            _csc_storeRefImage(img);
        } else {
            _cpr8(img);
        }

        _markOutput();
    }
}
