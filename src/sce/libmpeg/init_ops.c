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

void _initSeqAgain(void) {
    _isMpeg2 = 0;
    _ipuSetMPEG1(1);
}
