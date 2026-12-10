#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern int _tmpRefBase;
extern int _trFrameNumberA;
extern int _tmpRefGOPreset;

void func_001E0BE0(void) {
    static int wrapped = 0;
    static int lastRef = 0;

    if (_picture_coding_type != 3 && _temporal_reference != lastRef) {
        if (wrapped != 0) {
            wrapped = 0;
            _tmpRefBase += 0x400;
        }

        if (_temporal_reference < lastRef && _tmpRefGOPreset == 0) {
            wrapped = 1;
        }

        _tmpRefGOPreset = 0;
        lastRef = _temporal_reference;
    }

    _trFrameNumber = _tmpRefBase + _temporal_reference;
    if (wrapped != 0 && lastRef >= _temporal_reference) {
        _trFrameNumber = _tmpRefBase + _temporal_reference + 0x400;
    }

    _trFrameNumberA = _trFrameNumberA < _trFrameNumber ? _trFrameNumber : _trFrameNumberA;
}
