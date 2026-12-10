#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern int mpcTop32Dirty[10];

int _peepBit(int bits) {
    if (_isTop32dirty != 0 || _top32len < bits) {
        int n = 0;
        long long v;

        while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
            if (n++ >= 5001) {
                _dispatchMpegCbNodata(_theSceMpeg);
                n = 0;
            }
        }

        *IPU_CMD = 0x40000000;
        _isTop32dirty = mpcTop32Dirty[4];
        v = _waitIpuIdle64();
        _top32 = (int)v;
        _top32len = 32;
    }

    return (unsigned int)_top32 >> (32 - bits);
}
