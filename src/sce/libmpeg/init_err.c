#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include <libipu.h>

extern sceMpeg *_theSceMpeg;
extern int sceMpegSprTag;
extern int sceMpegRefBlockp;
extern int sceMpegBsDatap;

extern struct mbcontInit {
    int refBuf0;
    int ipuBuf0;
    int rest0[78];
    void *refBuf1;
    void *ipuBuf1;
    int rest1[78];
    float cur;
} _mbcont;

void _ErrMessage(char *msg) {
    printf("[MPEG ERROR]%s\n", msg);
}

void _Error1(char *fmt, int val) {
    char buf[0x100];

    sprintf(buf, fmt, val);
    _Error(buf);
}

void _Error(char *msg) {
    sceMpeg *mp = _theSceMpeg;

    if (mp != 0) {
        MpegSys *p = mp->sys;

        if (p != 0) {
            if (p->cb[0].func != 0) {
                int local[2];

                local[0] = 0;
                local[1] = (int)msg;
                _dispatchMpegCallback(mp, local);

                return;
            }
        }
    }

    _ErrMessage(msg);
}
