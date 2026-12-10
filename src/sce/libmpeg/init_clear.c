/* libmpeg.a(init.o): _clearOnce. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>
#include <libipu.h>

extern int sceMpegSprBase;

extern struct mbcontInit {
    int refBuf0;
    int ipuBuf0;
    int rest0[78];
    void *refBuf1;
    void *ipuBuf1;
    int rest1[78];
    float cur;
} _mbcont;

void _clearOnce(void) {
    int v;

    _ipuSetMPEG1(1);
    v = sceMpegSprBase;
    _mbcont.refBuf0 = v;
    _mbcont.ipuBuf0 = v + 0x1800;
    _mbcont.refBuf1 = (void *)(v + 0x1B00);
    _mbcont.ipuBuf1 = (void *)(v + 0x3300);
    _mbcont.cur = 0.0f;
}
