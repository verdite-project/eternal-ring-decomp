#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

int _waitBdecOut(void) {
    int a[8];
    int b[8];
    int ret = 1;
    int bp;
    long long top;

    _waitIpuIdle();
    while (*D3_QWC != 0 && (*IPU_CTRL & 0x4000) == 0) {
        if (*D4_QWC == 0 && (*D4_CHCR & 0x100) == 0) {
            a[0] = 1;
            _dispatchMpegCallback(_theSceMpeg, a);
        }
    }

    bp = *IPU_BP;
    top = *(long long *)IPU_TOP;
    _top32 = top;
    if (top < 0) {
        _top32len = (bp & 0x1F) != 0 ? 32 - (bp & 0x1F) : 0;
    } else {
        _top32len = 32;
    }

    if ((*IPU_CTRL & 0x4000) != 0) {
        _Error("Error code detected(BDEC)");
        ret = 0;
        b[0] = 2;
        _dispatchMpegCallback(_theSceMpeg, b);
        *(int *)IPU_CTRL = 0x40000000;
        b[0] = 3;
        _dispatchMpegCallback(_theSceMpeg, b);
        *D3_CHCR = 0;
        *D3_QWC = 0;
    }

    return ret;
}
