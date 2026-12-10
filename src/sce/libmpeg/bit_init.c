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

void _sysbitInit(int *bs, int base, int wrap, int size) {
    bs[2] = base;
    bs[3] = base;
    *(long long *)bs = 0;
    bs[4] = 0;
    *(long long *)(bs + 6) = 0;
    bs[8] = wrap;
    bs[9] = wrap + size;
    bs[0xA] = size;
    _sysbitFlush((SysBit *)bs, 0);
}

int _sysbitNext(void *bs, int n) {
    return *(unsigned long long *)bs >> (64 - n);
}
