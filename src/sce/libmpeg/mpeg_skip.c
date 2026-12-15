#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _decodeOrSkip(sceMpeg *mp, int count, int limit) {
    if (_picture_structure != 3) {
        return _decodeOrSkipField(mp, count, limit);
    }

    return _decodeOrSkipFrame(mp, count, limit);
}

int _decodeOrSkipField(sceMpeg *mp, int count, int limit) {
    MpegSys *sys;
    int should_decode;
    int decoded;
    int expected_field;
    int frame;

    sys = mp->sys;
    _isSecondField = 0;
    should_decode = 0;
    if (limit == -1 || count < limit) {
        should_decode = 1;
    }

    if (sys->outState == 0) {
        mp->frameCount = 0;
        sys->outState = 1;
    }

    if (_updateRefImage(0) && should_decode) {
        _decPicture(_totalFrames, sys->refCount);
    }

    _isSecondField = 1;
    if (!_nextHeader()) {
        _sceMpegFlush(mp);
        sys->isEnd = 1;

        return 0;
    }

    expected_field = sys->picStructure == 1 ? 2 : 1;
    if (_picture_structure != expected_field) {
        return -1;
    }

    decoded = 0;
    if (_updateRefImage(1)) {
        decoded = 1;
    }

    decoded = decoded && should_decode && _decPicture(_totalFrames, sys->refCount);
    _outputFrame(_totalFrames, sys->refCount);
    _isSecondField = 0;
    frame = _totalFrames;
    mp->frameCount = frame - sys->frameBase;
    _totalFrames = frame + 1;
    sys->refCount++;
    if (!should_decode) {
        _dispatchMpegCbNodata(mp);
    }

    return decoded;
}
