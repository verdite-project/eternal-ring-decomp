#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern int mpcTop32Dirty[10];

int _ipuVdec(int tbl) {
    long long v;
    int cmd;
    int bp;
    long long top;
    int m = 0;
    int n = 0;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            n = 0;
        }
    }

    cmd = (tbl << 26) | 0x30000000;
    *IPU_CMD = cmd;
    _isTop32dirty = mpcTop32Dirty[cmd >> 28];
    while ((v = *(volatile long long *)IPU_CMD) < 0) {
        if (m++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            m = 0;
        }
    }

    bp = *IPU_BP;
    /* IPU_TOP is read once, after the command has retired: a plain read */
    top = *(long long *)IPU_TOP;
    _top32 = top;
    if (top < 0) {
        _top32len = (-(bp & 0x1F)) & 0x1F;
    } else {
        _top32len = 32;
    }

    _isError = ((int)v == 0);

    return (short)v;
}
