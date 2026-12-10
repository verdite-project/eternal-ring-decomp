#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

void _outputFrame(int frame, int refCount) {
    MpegSys *p = _theSceMpeg->sys;

    if (refCount != 0) {
        int *top;
        int *bot;

        if (_picture_structure == 3) {
            if (_picture_coding_type == 3) {
                top = _zFrame;
            } else {
                top = _forwFrame;
            }

            _dispRefImage(top, frame - 1);
        } else {
            if (_picture_coding_type == 3) {
                top = _zTop;
                bot = _zBot;
            } else {
                top = _forwTop;
                bot = _forwBot;
            }

            _dispRefImageField(top, bot, frame - 1);
        }
    }

    if (p->ptmState == 1) {
        p->ptmState = 2;
    }
}
