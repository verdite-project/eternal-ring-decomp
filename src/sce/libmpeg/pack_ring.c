#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    int scrExt;
    int scrBase;
    int scrBase32;
    int hasSysHdr;
} PackHeader;

typedef struct {
    long long id;
    int length;
    int scramble;
    long long pts;
    long long dts;
    int pos;
    int datalen;
    int startpos;
} PesPkt;

typedef struct {
    PackHeader pack;
    int pad10[2];
    PesPkt pes;
    int pad48[2];
} PssPkt;

typedef enum {
    MPEG_CB_ERROR,
    MPEG_CB_NODATA,
    MPEG_CB_STOPDMA,
    MPEG_CB_RESTARTDMA,
    MPEG_CB_BACKGROUND,
    MPEG_CB_TIMESTAMP,
    MPEG_CB_STR
} MpegCbType;

typedef struct {
    MpegCbType type;
    unsigned char *header;
    unsigned char *data;
    unsigned int len;
    long long pts;
    long long dts;
} DemuxRec;

typedef struct StrCb {
    long long id;
    unsigned long long mask;
    sceMpegCallback func;
    void *arg;
} StrCb;

int _pack_header(int *bs, PackHeader *pkt);
int _PES_packet(int *bs, PesPkt *pkt);

int sceMpegDemuxPssRing(sceMpeg *mp, void *buf, int size, int ring, int ringSize) {
    int bsbuf[12];
    PssPkt pktbuf;
    int *bs;
    PssPkt *pkt = &pktbuf;
    DemuxRec rec;
    MpegSys *p = mp->sys;
    sceMpegCallback func = 0;
    void *arg = 0;
    StrCb *tbl = p->strCb;
    int ret = 0;
    int i;
    int cont = 1;

    _sysbitInit(bsbuf, (int)buf, ring, ringSize);
    bs = bsbuf;
    i = 0;
    if (p->nStrCb > 0) {
        StrCb *q = tbl;

        do {
            if (q->id == 0xBDFF000000LL) {
                func = q->func;
                arg = q->arg;
            }

            q++;
            i++;
            if (func != 0) {
                break;
            }
        } while (i < p->nStrCb);
    }

    do {
        if (_sysbitNext(bs, 32) == 0x1BA) {
            _pack_header(bs, &pkt->pack);
        }

        while (_sysbitNext(bs, 24) == 1 && _sysbitNext(bs, 32) != 0x1BA &&
                _sysbitNext(bs, 32) != 0x1B9 && *(unsigned long long *)(bs + 6) < size * 8 &&
                cont != 0) {
            _PES_packet(bs, &pkt->pes);
            if (*(unsigned long long *)(bs + 6) > size * 8) {
                continue;
            }

            for (i = 0; i < p->nStrCb; i++) {
                if (tbl[i].id == (pkt->pes.id & tbl[i].mask)) {
                    rec.type = MPEG_CB_STR;
                    rec.header = (unsigned char *)_sysbitPtr(bs, pkt->pes.startpos);
                    rec.data = (unsigned char *)_sysbitPtr(bs, pkt->pes.pos);
                    rec.len = pkt->pes.datalen;
                    rec.pts = pkt->pes.pts;
                    rec.dts = pkt->pes.dts;
                    cont = tbl[i].func(mp, &rec, tbl[i].arg);
                    break;
                }
            }

            if (i == p->nStrCb && func != 0) {
                rec.type = MPEG_CB_STR;
                rec.header = (unsigned char *)_sysbitPtr(bs, pkt->pes.startpos);
                rec.data = (unsigned char *)_sysbitPtr(bs, pkt->pes.pos);
                rec.len = pkt->pes.datalen;
                rec.pts = pkt->pes.pts;
                rec.dts = pkt->pes.dts;
                cont = func(mp, &rec, arg);
            }

            if (cont != 0) {
                ret = (int)(*(unsigned long long *)(bs + 6) >> 3);
            }
        }

        if (size * 8 < *(unsigned long long *)(bs + 6)) {
            return ret;
        }
    } while (_sysbitNext(bs, 32) == 0x1BA);

    return ret;
}
