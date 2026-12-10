#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _sceMpegFlush(sceMpeg *mp) {
    MpegSys *p = mp->sys;
    int ret = 0;

    if (p->refCount != 0 && p->outState != 0) {
        _lastFrame(_totalFrames);
        mp->frameCount = _totalFrames - p->frameBase;
        p->refCount = 0;
        ret = 1;
    }

    return ret;
}
