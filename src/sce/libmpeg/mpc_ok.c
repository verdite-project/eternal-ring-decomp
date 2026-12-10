#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

int _isOutSizeOK(int *p) {
    MpegSys *c = _theSceMpeg->sys;
    int h = c->buffHeight;
    int flag;

    if (h != 0) {
        flag = c->buffWidth >= p[0x4 / 4] && h >= p[0x8 / 4];
    } else {
        flag = c->buffSize >= p[0xC / 4] * p[0x10 / 4];
    }

    if (flag == 0) {
        char buf[0x100];

        sprintf(buf, "Too small buffer size for %dx%d picture\n", p[0x4 / 4], p[0x8 / 4]);
        _Error(buf);
    }

    return flag;
}
