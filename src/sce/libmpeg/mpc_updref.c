#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _updateRefImage(int second) {
    int *out = 0;
    int ret = 0;
    int n = _picture_structure == 3 ? 2 : 4;
    MpegSys *r = _theSceMpeg->sys;

    if (_picture_coding_type == 3) {
        _curFrame = _zFrame;
        _curTop = _zTop;
        _curBot = _zBot;
        if (r->iCount + r->pCount >= n) {
            r->brokenLink = 0;
            _broken_link = 0;
            _closed_gop = 0;
        }

        if ((r->brokenLink != 0 || _broken_link != 0) && _closed_gop == 0) {
            _forwFrame[0x28 / 4] = 0;
            _forwTop[0x28 / 4] = 0;
            _forwBot[0x28 / 4] = 0;
        }

        r->brokenLink = 0;
        _broken_link = 0;
        if (_picture_structure == 3) {
            if ((_forwFrame[0x28 / 4] == 1 || _closed_gop != 0) && _backFrame[0x28 / 4] == 1) {
                ret = 1;
            }
        } else {
            if (((_forwTop[0x28 / 4] == 1 && _forwBot[0x28 / 4] == 1) || _closed_gop != 0) &&
                    _backTop[0x28 / 4] == 1 && _backBot[0x28 / 4] == 1) {
                ret = 1;
            }
        }
    } else {
        if (second == 0) {
            int *t;

            t = _forwFrame;
            _forwFrame = _backFrame;
            _backFrame = t;
            t = _forwTop;
            _forwTop = _backTop;
            _backTop = t;
            t = _forwBot;
            _forwBot = _backBot;
            _backBot = t;
        }

        _curFrame = _backFrame;
        _curTop = _backTop;
        _curBot = _backBot;
        if (_picture_structure == 3) {
            if (_picture_coding_type != 2 || _forwFrame[0x28 / 4] == 1) {
                ret = 1;
            }
        } else {
            int *q = _picture_structure == 1 ? _backBot : _backTop;

            if (_picture_coding_type != 2 || (second != 0 && q[0x28 / 4] == 1) ||
                    (_forwTop[0x28 / 4] == 1 && _forwBot[0x28 / 4] == 1)) {
                ret = 1;
            }
        }
    }

    switch (_picture_structure) {
    case 3:
        out = _curFrame;
        break;
    case 1:
        out = _curTop;
        break;
    case 2:
        out = _curBot;
        break;
    }

    out[0x28 / 4] = 0;
    ((long long *)out)[0x18 / 8] = _headerPts;
    ((long long *)out)[0x20 / 8] = _headerDts;
    out[0x2C / 4] = _picture_coding_type;
    out[0x30 / 4] = _picture_structure;
    out[0x34 / 4] = _progressive_sequence;
    out[0x38 / 4] = _progressive_frame;
    out[0x3C / 4] = _top_field_first;
    out[0x40 / 4] = _repeat_first_field;
    out[0x44 / 4] = _frame_center_horizontal_offset[0];
    out[0x48 / 4] = _frame_center_horizontal_offset[1];
    out[0x4C / 4] = _frame_center_horizontal_offset[2];
    out[0x50 / 4] = _frame_center_vertical_offset[0];
    out[0x54 / 4] = _frame_center_vertical_offset[1];
    out[0x58 / 4] = _frame_center_vertical_offset[2];
    out[0x5C / 4] = _display_horizontal_size;
    out[0x60 / 4] = _display_vertical_size;

    return ret;
}
