#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    int scrExt;
    int scrBase;
    int scrBase32;
    int hasSysHdr;
} PackHeader;

typedef struct {
    unsigned long long id;
    unsigned long long mask;
} StrDesc;

extern StrDesc scePackStreamDesc[10];

int sceMpegDemuxPss(void *mp, void *buf, int size) {
    return sceMpegDemuxPssRing(mp, buf, size, 0, -1);
}
