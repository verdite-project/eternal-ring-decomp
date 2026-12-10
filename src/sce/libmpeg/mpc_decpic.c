#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

int _decPicture(int frame, int refCount) {
    int *img;
    int ret;

    if (_picture_structure == 3 && _isSecondField != 0) {
        _Error("odd number of field pictures");
        _isSecondField = 0;
    }

    switch (_picture_structure) {
    case 3:
        img = _curFrame;
        break;
    case 1:
        img = _curTop;
        break;
    case 2:
        img = _curBot;
        break;
    default:
        img = _curFrame;
        _Error("unknown picture sutructure");
        break;
    }

    ret = _pictureData0(frame);
    if (ret != 0) {
        img[0x28 / 4] = 1;
    }

    return ret;
}
