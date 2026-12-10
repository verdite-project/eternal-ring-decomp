#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern int mpcTop32Dirty[10];

void _flushBuf(int bits) {
    int n = 0;
    unsigned int cmd;
    long long v;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            n = 0;
        }
    }

    cmd = 0x40000000 | (unsigned int)bits;
    *IPU_CMD = cmd;
    _isTop32dirty = mpcTop32Dirty[cmd >> 28];
    v = _waitIpuIdle64();
    _top32 = (int)v;
    _top32len = 32;
}
