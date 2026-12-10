/* libmpeg.a(mpc.o): _groupOfPicturesHeader and _quantMatrixExtension. */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern int _tmpRefBase;
extern int _trFrameNumberA;
extern int _tmpRefGOPreset;

void _groupOfPicturesHeader(void) {
    MpegSys *p = _theSceMpeg->sys;

    p->brokenLink = 0;
    _tmpRefBase = _trFrameNumberA + 1;
    _tmpRefGOPreset = 1;
    _drop_frame_flag = _nextBit(1);
    _time_code_hours = _nextBit(5);
    _time_code_minutes = _nextBit(6);
    _nextBit(1);
    _time_code_seconds = _nextBit(6);
    _time_code_pictures = _nextBit(6);
    _closed_gop = _nextBit(1);
    _broken_link = _nextBit(1);
    _extensionAndUserData();
}

void _quantMatrixExtension(void) {
    if ((_load_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x50000000);
        _waitIpuIdle();
    }

    if ((_load_non_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x58000000);
        _waitIpuIdle();
    }

    if (_nextBit(1) != 0) {
        _Error("load_chroma_intra_quantizer_matrix == 1");
    }

    if (_nextBit(1) != 0) {
        _Error("load_chroma_non_intra_quantizer_matrix == 1");
    }
}
