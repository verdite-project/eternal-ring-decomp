#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit) {
    int skip = 0;
    int ret;
    int t;
    int second;
    MpegSys *p = mp->sys;

    if (limit == -1 || count < limit) {
        int ok;
        int decoded;

        if (p->outState == 0) {
            mp->frameCount = 0;
            p->outState = 1;
        }

        ok = _updateRefImage(0);
        decoded = 0;
        if (ok != 0) {
            decoded = _decPicture(_totalFrames, p->refCount) != 0;
        }

        ret = decoded;
    } else {
        ret = _updateRefImage(0);
        _dispatchMpegCbNodata(mp);
        skip = 1;
    }

    _outputFrame(_totalFrames, p->refCount);
    if (_picture_structure != 3 && skip == 0) {
        _isSecondField = _isSecondField == 0;
    }

    t = _totalFrames;
    second = _isSecondField;
    mp->frameCount = t - p->frameBase;
    if (second == 0) {
        int f = p->refCount;

        _totalFrames = t + 1;
        p->refCount = f + 1;
    }

    return ret;
}
