/* libmpeg.a(pack.o): _pack_header and _system_header. */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    int scrExt;
    int scrBase;
    int scrBase32;
    int hasSysHdr;
} PackHeader;

int _system_header(int *bs, PackHeader *pkt);

int _pack_header(int *bs, PackHeader *pkt) {
    unsigned int i = 0;
    unsigned int a, b, c, n;
    int last;

    _sysbitGet(bs, 0x22);
    a = _sysbitGet(bs, 0x3);
    _sysbitMarker(bs);
    b = _sysbitGet(bs, 0xF);
    _sysbitMarker(bs);
    c = _sysbitGet(bs, 0xF);
    _sysbitMarker(bs);
    pkt->scrExt = _sysbitGet(bs, 0x9);
    _sysbitGet(bs, 0x1E);
    n = _sysbitGet(bs, 0x3);
    pkt->scrBase32 = (a >> 2) & 1;
    pkt->scrBase = (a << 30) | (b << 15) | c;
    for (i = 0; i < n; i++) {
        _sysbitGet(bs, 0x8);
    }

    last = _sysbitNext(bs, 0x20);
    if (last != 0x1BB) {
        goto unset;
    }

    pkt->hasSysHdr = 1;
    _system_header(bs, pkt);
    goto end;
unset:
    pkt->hasSysHdr = 0;
end:

    return 1;
}

int _system_header(int *bs, PackHeader *pkt) {
    _sysbitGet(bs, 0x38);
    _sysbitGet(bs, 0x28);
    while (_sysbitNext(bs, 1) == 1) {
        _sysbitGet(bs, 0x18);
    }

    return 1;
}
