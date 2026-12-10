#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _dispRefImageField(int *top, int *bot, int frame) {
    MpegSys *r = _theSceMpeg->sys;
    int *f;
    int *s;
    int m = 0;

    if (_picture_structure == 2) {
        f = top;
        s = bot;
        m = 0x40;
    } else {
        f = bot;
        s = top;
    }

    _getPtsDtsFlags(f, &_theSceMpeg->pts, &_theSceMpeg->dts, &_theSceMpeg->flags);
    r->lastPts = (int)_theSceMpeg->pts;
    r->lastShow = 1;
    _getPtsDtsFlags(s, &_theSceMpeg->pts2nd, &_theSceMpeg->dts2nd, &_theSceMpeg->flags2nd);
    r->lastPts = (int)_theSceMpeg->pts2nd;
    r->lastShow = 1;
    _theSceMpeg->flags |= m;
    _theSceMpeg->flags2nd |= m;
    r->dispWidth = f[0x5C / 4];
    r->dispHeight = f[0x60 / 4];
    r->centerOffX[0] = f[0x44 / 4];
    r->centerOffX[1] = s[0x48 / 4];
    r->centerOffY[0] = f[0x50 / 4];
    r->centerOffY[1] = s[0x54 / 4];
    if (_isOutSizeOK(top) && top[0x28 / 4] == 1 && bot[0x28 / 4] == 1) {
        top[0x10 / 4] <<= 1;
        if (r->csc != 0) {
            _csc_storeRefImage(top);
        } else {
            _cpr8(top);
        }

        top[0x10 / 4] >>= 1;
        _markOutput();
    }
}
