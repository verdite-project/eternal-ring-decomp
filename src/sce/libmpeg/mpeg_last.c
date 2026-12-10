#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _lastFrame(int frame) {
    if (_isSecondField != 0) {
        _Error("the second field is missing");
    } else if (_picture_structure == 3) {
        _dispRefImage(_backFrame, frame - 1);
    } else {
        _dispRefImageField(_backTop, _backBot, frame - 1);
    }

    _isSecondField = 0;
}
