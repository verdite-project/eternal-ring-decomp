#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern int mpcTop32Dirty[10];

unsigned int _nextBit(int bits) {
    int n = 0;
    unsigned int val;
    unsigned int cmd;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            n = 0;
        }
    }

    if (_isTop32dirty != 0 || _top32len < bits) {
        *IPU_CMD = 0x40000000;
        _isTop32dirty = mpcTop32Dirty[4];
        _top32 = (int)_waitIpuIdle64();
    }

    _top32len = 32;
    val = (unsigned int)_top32 >> (32 - bits);
    cmd = 0x40000000 | (unsigned int)bits;
    *IPU_CMD = cmd;
    _isTop32dirty = mpcTop32Dirty[cmd >> 28];
    _top32 = (int)_waitIpuIdle64();

    return val;
}
