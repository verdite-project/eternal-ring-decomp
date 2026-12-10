/* libmpeg.a(mpc.o): _getPtsDtsFlags. */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _getPtsDtsFlags(int *img, long long *pts, long long *dts, long long *flags) {
    MpegSys *s = _theSceMpeg->sys;
    long long t;
    int show;
    int last;
    int carry;

    if (s->usePtsGap != 0) {
        t = *(long long *)&img[0x18 / 4];
        if (t < 0 && (last = s->lastPts) >= 0) {
            show = (int)s->lastShow;
            carry = (int)((long long)(show & 1) * (s->ptsGap & 1) * (s->halfCount & 1));
            *pts = last + ((int)((s->ptsGap * show) >> 1) + carry);
            if ((long long)(show & 1) * (s->ptsGap & 1) != 0) {
                s->halfCount = s->halfCount + 1;
            }
        } else {
            *pts = t;
        }
    } else {
        *pts = *(long long *)&img[0x18 / 4];
    }

    if (s->ptmState == 2) {
        long long ptm = s->ptm;

        if (ptm >= 0) {
            *pts = ptm;
            s->ptmState = 0;
            s->ptm = -1;
        }
    }

    *dts = *(long long *)&img[0x20 / 4];
    *flags = ((long long)img[0x34 / 4] << 8) | ((long long)img[0x38 / 4] << 7) |
             ((long long)img[0x3C / 4] << 6) | ((long long)img[0x40 / 4] << 5) |
             ((long long)img[0x30 / 4] << 3) | img[0x2C / 4];
}
