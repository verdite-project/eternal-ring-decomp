/* libmpeg.a(mpeg.o): sceMpegInit.._alalcRest (0x001DB848..0x001DBEF8). */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include <libipu.h>

void sceMpegInit(void) {
    *D3_QWC = 0;
    *D3_CHCR &= 0xFFFFFEFF;
    *D4_QWC = 0;
    *D4_CHCR &= 0xFFFFFEFF;
    sceIpuInit();
}

int sceMpegCreate(sceMpeg *mp, void *buf, int size) {
    MpegSys *p = (MpegSys *)((((unsigned int)buf + 3) >> 2) << 2);
    unsigned int n = size - ((char *)p - (char *)buf);

    if (n < sizeof(MpegSys)) {
        _Error("The size of work area is too small");

        return 0;
    }

    mp->sys = p;
    _alalcInit(&p->heap, (int)(p + 1), n - sizeof(MpegSys));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    p->centerOffX[0] = 0;
    p->centerOffX[1] = 0;
    p->centerOffX[2] = 0;
    p->centerOffY[0] = 0;
    p->centerOffY[1] = 0;
    p->centerOffY[2] = 0;
    p->dispWidth = 0;
    p->dispHeight = 0;
    p->picStructure = 0;
    p->imageBuff = 0;
    p->buffWidth = 0;
    p->buffHeight = 0;
    p->buffSize = 0;
    p->brokenLink = 0;
    p->ptmState = 0;
    p->cb[0].func = 0;
    p->cb[1].func = 0;
    p->cb[4].func = 0;
    p->cb[5].func = 0;
    p->cb[6].func = 0;
    p->ptm = -1;
    p->cb[2].func = _defStopDMA;
    p->cb[3].func = _defRestartDMA;
    p->strCb = (struct StrCb *)_alalcAlloc(&p->heap, 0x600, 8);
    p->nStrCb = 0;
    p->frameBuff[0] = 0;
    p->frameBuff[1] = 0;
    p->frameBuff[2] = 0;
    p->usePtsGap = 0;
    p->ptsGap = 0;
    p->lastShow = 0;
    p->halfCount = 0;
    p->frameBase = 0;
    p->lastPts = -1;
    p->csc = 1;
    _theSceMpeg = mp;
    p->ni = -1;
    p->np = -1;
    p->nb = -1;
    _clearOnce();
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    _forwFrame = _refFrame0;
    _backFrame = _refFrame1;
    _zFrame = _refFrame2;
    _forwTop = _refTop0;
    _backTop = _refTop1;
    _zTop = _refTop2;
    _forwBot = _refBot0;
    _backBot = _refBot1;
    _zBot = _refBot2;
    _alalcSetDynamic(&p->heap);
}

int sceMpegDelete(sceMpeg *m) {
    return 1;
}

void sceMpegAddBs(int a0, int data, int size) {
    int rounded = (size + 0x13) / 16 * 16;

    _bsDatap = data;
    _bsDataSize = rounded;
    _sendDataToIPU(data, rounded);
}

int sceMpegGetPicture(sceMpeg *mp, unsigned int buf, int size) {
    MpegSys *p = mp->sys;

    buf = (buf & 0x0FFFFFFF) | 0x20000000;
    p->csc = 1;
    p->imageBuff = buf;
    p->buffSize = size;
    p->buffHeight = 0;
    p->buffWidth = 0;

    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int buf, int size, int a3) {
    MpegSys *p = mp->sys;

    p->buffSize = size;
    p->imageBuff = (buf & 0x0FFFFFFF) | 0x20000000;
    p->csc = 0;
    p->buffHeight = 0;
    p->buffWidth = 0;

    return _getpic(mp);
}

int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int buf, int mbw, int mbh) {
    MpegSys *p = mp->sys;
    int prod;

    p->buffHeight = mbh << 4;
    p->imageBuff = (buf & 0x0FFFFFFF) | 0x20000000;
    prod = mbw * mbh;
    p->buffSize = prod;
    p->buffWidth = mbw << 4;
    p->csc = 0;

    return _getpic(mp);
}

void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb) {
    MpegSys *p = mp->sys;

    p->ni = ni;
    p->np = np;
    p->nb = nb;
}

void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb) {
    MpegSys *p = mp->sys;

    *ni = p->ni;
    *np = p->np;
    *nb = p->nb;
}

int sceMpegIsEnd(sceMpeg *mp) {
    return mp->sys->isEnd;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp) {
    MpegSys *p = mp->sys;

    return p->refCount == 0;
}

void sceMpegReset(sceMpeg *mp) {
    MpegSys *p = mp->sys;

    p->isEnd = 0;
    p->refCount = 0;
    p->outState = 0;
    mp->frameCount = 0;
    p->lastPts = -1;
    p->frameBase = 0;
    _clearEach();
    _totalFrames = 0;
    _initSeqAgain();
}

int sceMpegClearRefBuff(sceMpeg *mp) {
    if (_forwFrame != 0) {
        *(int *)((char *)_forwFrame + 0x28) = 0;
    }

    if (_forwTop != 0) {
        *(int *)((char *)_forwTop + 0x28) = 0;
    }

    if (_forwBot != 0) {
        *(int *)((char *)_forwBot + 0x28) = 0;
    }

    if (_backFrame != 0) {
        *(int *)((char *)_backFrame + 0x28) = 0;
    }

    if (_backTop != 0) {
        *(int *)((char *)_backTop + 0x28) = 0;
    }

    if (_backBot != 0) {
        *(int *)((char *)_backBot + 0x28) = 0;
    }

    return 1;
}

sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *data) {
    MpegSys *p = mp->sys;
    sceMpegCallback old;

    p->cb[type].data = data;
    old = p->cb[type].func;
    p->cb[type].func = func;

    return old;
}

int _dispatchMpegCallback(sceMpeg *mp, int *cbdata) {
    int rv = 0;

    if (mp != 0) {
        MpegSys *p = mp->sys;

        if (p != 0) {
            int type = *cbdata;
            sceMpegCallback fn = p->cb[type].func;

            if (fn != 0) {
                rv = fn(mp, cbdata, p->cb[type].data);
            }
        }
    }

    return rv;
}

void _dispatchMpegCbNodata(sceMpeg *mp) {
    int buf[8];

    buf[0] = 1;
    _dispatchMpegCallback(mp, buf);
}

void sceMpegSetDefaultPtsGap(sceMpeg *mp, long long gap) {
    MpegSys *p = mp->sys;

    p->usePtsGap = 1;
    p->ptsGap = gap;
}

void sceMpegResetDefaultPtsGap(sceMpeg *mp) {
    MpegSys *p = mp->sys;

    p->usePtsGap = 0;
    p->ptsGap = 0;
}

void sceMpegSetImageBuff(int buff) {
    MpegSys *q = _theSceMpeg->sys;

    q->imageBuff = buff;
}

int sceMpegDispWidth(sceMpeg *mp) {
    return mp->sys->dispWidth;
}

int sceMpegDispHeight(sceMpeg *mp) {
    return mp->sys->dispHeight;
}

int *sceMpegDispCenterOffX(sceMpeg *mp) {
    return mp->sys->centerOffX;
}

/* returns the horizontal offsets too, as the ROM's code does */
int *sceMpegDispCenterOffY(sceMpeg *mp) {
    return mp->sys->centerOffX;
}

int sceSetBrokenLink(sceMpeg *mp, int pending) {
    MpegSys *p = mp->sys;
    int old = p->brokenLink;

    p->brokenLink = pending;

    return old;
}

void sceSetPtm(sceMpeg *mp, long long ptm) {
    MpegSys *p = mp->sys;

    p->ptm = ptm;
    p->ptmState = 1;
}

void _alalcInit(MpegHeap *heap, int base, int size) {
    heap->base = base;
    heap->size = size;
    heap->cur = base;
    heap->dynamic = base;
}

void _alalcSetDynamic(MpegHeap *heap) {
    heap->dynamic = heap->cur;
}

void _alalcFree(MpegHeap *heap) {
    heap->cur = heap->dynamic;
}

int _alalcAlloc(MpegHeap *heap, int size, unsigned int align) {
    unsigned int rounded;
    unsigned int total;

    rounded = ((heap->cur + align - 1) / align) * align;
    total = rounded + size;
    if (heap->base + heap->size >= total) {
        heap->cur = total;

        return rounded;
    }

    _Error("work area size is too small");

    return 0;
}

int _alalcRest(MpegHeap *heap) {
    return heap->base + heap->size - heap->cur;
}

int _getpic(sceMpeg *mp) {
    int code = 1;
    int ret = 0;
    MpegSys *p = mp->sys;
    int v = p->imageBuff;

    p->isEnd = 0;
    if ((v & 0x3F) != 0) {
        _Error1("image buffer needs to be aligned to 64byte boundary(0x%08x)", v);

        return -1;
    }

    _isOutputPicture = 0;
    do {
        if (ret != -1) {
            do {
                code = _nextHeader();
            } while (code != 0 && _picture_structure != p->picStructure);
        }

        switch (code) {
        case 0:
            _sceMpegFlush(mp);
            p->isEnd = 1;
            break;
        case 1:
            p->bCount = 0;
            p->pCount = 0;
            p->iCount = 0;
            ret = _decodeOrSkip(mp, 0, p->ni);
            p->iCount = p->iCount + 1;
            break;
        case 2:
            ret = _decodeOrSkip(mp, p->pCount, p->np);
            p->pCount = p->pCount + 1;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, p->bCount, p->nb);
            p->bCount = p->bCount + 1;
            break;
        }
    } while (_isOutputPicture == 0);

    return 1;
}
