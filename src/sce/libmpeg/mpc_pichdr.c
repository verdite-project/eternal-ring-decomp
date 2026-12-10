#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void func_001E0BE0(void);

void _pictureHeader(void) {
    _temporal_reference = _nextBit(10);
    _picture_coding_type = _nextBit(3);
    _vbv_delay = _nextBit(16);
    if (_picture_coding_type == 2 || _picture_coding_type == 3) {
        _full_pel_forward_vector = _nextBit(1);
        _forward_f_code = _nextBit(3);
    }

    if (_picture_coding_type == 3) {
        _full_pel_backward_vector = _nextBit(1);
        _backward_f_code = _nextBit(3);
    }

    _extrainfo();
    _extensionAndUserData();
    func_001E0BE0();
}
