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

int _RefImageInit(int *img, int width, int height) {
    img[0x4 / 4] = width;
    img[0x8 / 4] = height;
    img[0xC / 4] = width >> 4;
    img[0x10 / 4] = height >> 4;

    return 1;
}
