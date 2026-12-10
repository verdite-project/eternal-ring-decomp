#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

void _nextStartCode(void) {
    int v;

    _waitIpuIdle();
    v = (-(*IPU_BP & 7)) & 7;
    if (v) {
        _flushBuf(v);
    }

    while (_peepBit(0x18) != 1) {
        _flushBuf(8);
    }
}

int _sliceB(void) {
    _qscqsc = _nextBit(5);
    if (_nextBit(1) != 0) {
        _intra_slice = _nextBit(1);
        _flushBuf(7);
        _extrainfo();
    } else {
        _intra_slice = 0;
    }

    return 0;
}

int _nextHeader(void) {
    int buf[8];
    unsigned int code;

    for (;;) {
        _nextStartCode();
        code = _nextBit(32);
        switch (code) {
        case 0x1B3:
            _sequenceHeader();
            break;
        case 0x1B8:
            _groupOfPicturesHeader();
            break;
        case 0x100:
            _pictureHeader();
            buf[0] = 5;
            *(long long *)&buf[2] = -1;
            *(long long *)&buf[4] = -1;
            _dispatchMpegCallback(_theSceMpeg, buf);
            _headerPts = *(long long *)&buf[2];
            _headerDts = *(long long *)&buf[4];

            return _picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}
