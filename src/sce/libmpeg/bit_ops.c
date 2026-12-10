#include "sdk/eekernel.h"
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    long long buf;
    unsigned char *base;
    unsigned char *p;
    unsigned int cnt;
    long long pos;
    unsigned char *wrap;
    unsigned char *end;
    int size;
} SysBit;

void _sysbitFlush(SysBit *bs, int n);

int _sysbitGet(int *self, int n) {
    int ret = _sysbitNext(self, n);

    _sysbitFlush((SysBit *)self, n);

    return ret;
}

int _sysbitMarker(int *self) {
    int ret = _sysbitNext(self, 1);

    _sysbitFlush((SysBit *)self, 1);

    return ret;
}

void _sysbitJump(int *bs, int bytes) {
    long long x = *(long long *)(bs + 6) + (bytes << 3);
    int v;

    *(long long *)bs = 0;
    bs[4] = 0;
    *(long long *)(bs + 6) = x;
    v = bs[2] + (int)(x >> 3);
    bs[3] = v;
    if ((unsigned int)v >= (unsigned int)bs[9]) {
        bs[3] = v - bs[10];
    }

    _sysbitFlush((SysBit *)bs, 0);
}

int _sysbitPtr(int *bs, int bits) {
    int v = bs[2] + (bits >> 3);

    if ((unsigned int)v >= (unsigned int)bs[9]) {
        v -= bs[10];
    }

    return v;
}
