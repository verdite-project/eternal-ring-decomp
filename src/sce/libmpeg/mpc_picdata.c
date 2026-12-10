#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern MCState _mbcont;

int _pictureData0(int frame) {
    int ret;
    int total = _widthMB * _heightMB;

    _mbcont.cur = 0;
    _mbcont.aux = 0;
    if (_picture_structure != 3) {
        total >>= 1;
    }

    while (1) {
        ret = _slice0(frame, total);
        if (ret != 1 && ret != 3) {
            break;
        }
    }

    _waitIpuIdle();
    if (_waitBdecOut() == 0) {
        ret = 2;
    }

    while ((*(volatile unsigned int *)D9_CHCR >> 8) & 1) {
    }

    if (ret == 0) {
        _doMC(_mbcont.cur == 0);
    }

    if (ret == 1 || ret == 2) {
        _Error("= Skip to the next picture =");
    }

    return ret == 0;
}
