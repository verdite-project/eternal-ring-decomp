#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern sceMpeg *_theSceMpeg;
extern unsigned char _defIQM[64];
extern unsigned char _defNIQM[64];

void func_001DC800(sceMpeg *mp);

void _sequenceHeader(void) {
    MpegSys *p = _theSceMpeg->sys;
    unsigned int v;

    p->picStructure = 0;
    v = _nextBit(32);
    _frame_rate_code = v & 0xF;
    _aspect_ratio_information = (v >> 4) & 0xF;
    _vertical_size = (v >> 8) & 0xFFF;
    _horizontal_size = v >> 20;
    if (_vertical_size > 2800) {
        _Error("vertical size > 2800");
    }

    v = _nextBit(30);
    _constrained_parameters_flag = v & 1;
    _vbv_buffer_size_value = (v >> 1) & 0x3FF;
    _bit_rate_value = v >> 12;
    if ((_load_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x50000000);
        _waitIpuIdle();
    } else {
        _setDefaultQM(0x50000000, _defIQM);
    }

    if ((_load_non_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x58000000);
        _waitIpuIdle();
    } else {
        _setDefaultQM(0x58000000, _defNIQM);
    }

    _extensionAndUserData();
    func_001DC800(_theSceMpeg);
}
