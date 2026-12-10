#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    unsigned long long id;
    unsigned long long mask;
} StrDesc;

extern StrDesc scePackStreamDesc[10];

int sceMpegAddStrCallback(sceMpeg *mp, int type, int ch, sceMpegCallback func, void *data) {
    int ret = 0;
    MpegSys *p = mp->sys;
    StrCb *tbl = p->strCb;
    long long id = _type2id(type, ch);
    int i;

    for (i = 0; i < p->nStrCb; i++) {
        if (id == tbl[i].id) {
            ret = (int)tbl[i].func;
            break;
        }
    }

    if (i < 0x40) {
        tbl[i].id = id;
        tbl[i].mask = scePackStreamDesc[type].mask;
        tbl[i].func = func;
        tbl[i].arg = data;
        p->nStrCb++;
    }

    return ret;
}
