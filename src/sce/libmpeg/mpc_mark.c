#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

extern MCState _mbcont;

int _markOutput(void) {
    MpegSys *q = _theSceMpeg->sys;

    if (q->outState != 2) {
        int v = _totalFrames;

        q->outState = 2;
        q->frameBase = v;
    }

    _isOutputPicture = 1;

    return 1;
}
