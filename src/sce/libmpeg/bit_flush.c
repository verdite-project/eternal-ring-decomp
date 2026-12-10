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

void _sysbitFlush(SysBit *bs, int n) {
    bs->buf <<= n;
    bs->cnt -= n;
    while (bs->cnt < 57) {
        bs->buf |= (long long)(*bs->p++) << (56 - bs->cnt);
        if (bs->p >= bs->end) {
            bs->p = bs->wrap;
        }

        bs->cnt += 8;
    }

    bs->pos += n;
}
