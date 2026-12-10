#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _decodeOrSkip(sceMpeg *mp, int count, int limit) {
    if (_picture_structure != 3) {
        return _decodeOrSkipField(mp, count, limit);
    }

    return _decodeOrSkipFrame(mp, count, limit);
}
