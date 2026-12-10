#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include <libipu.h>

extern sceMpeg *_theSceMpeg;
extern int sceMpegSprTag;
extern int sceMpegRefBlockp;
extern int sceMpegBsDatap;

extern struct mbcontInit {
    int refBuf0;
    int ipuBuf0;
    int rest0[78];
    void *refBuf1;
    void *ipuBuf1;
    int rest1[78];
    float cur;
} _mbcont;

static inline int _uncachedAddr(int addr) {
    return (addr & 0x0FFFFFFF) | 0x20000000;
}

void _initRefImages(int *frame0, int *frame1, int *frame2, int *top0, int *top1, int *top2,
        int *bot0, int *bot1, int *bot2, int y, int cb, int cr) {
    int size = _picWidth * _picHeight;

    *frame0 = _uncachedAddr(y);
    *frame1 = _uncachedAddr(cb);
    *frame2 = _uncachedAddr(cr);
    *top0 = _uncachedAddr(y);
    *top1 = _uncachedAddr(cb);
    *top2 = _uncachedAddr(cr);
    *bot0 = _uncachedAddr(y + size / 512 * 384);
    *bot1 = _uncachedAddr(cb + size / 512 * 384);
    *bot2 = _uncachedAddr(cr + size / 512 * 384);
}

void _setDefaultQM(int cmd, unsigned char *qm) {
    int buf[8];

    buf[0] = 2;
    _dispatchMpegCallback(_theSceMpeg, buf);
    _waitIpuIdle();
    *IPU_CMD = 0;
    _waitIpuIdle();
    /* channel 4 (to IPU) sends the four quadwords of the matrix */
    *D4_MADR = (int)qm & 0x0FFFFFFF;
    *D4_QWC = 4;
    *D4_CHCR = 0x101;
    _sendIpuCommand(cmd);
    _waitIpuIdle();
    buf[0] = 3;
    _dispatchMpegCallback(_theSceMpeg, buf);
}

void _sequenceExtension(void) {
    unsigned int v;
    int horiz_ext;
    int vert_ext;
    int bit_rate_ext;
    int vbv_ext;

    _isMpeg2 = 1;
    _ipuSetMPEG1(0);
    v = _nextBit(28);
    bit_rate_ext = (v >> 1) & 0xFFF;
    _chroma_format = (v >> 17) & 3;
    vert_ext = (v >> 13) & 3;
    horiz_ext = (v >> 15) & 3;
    if (_chroma_format != 1) {
        _Error("_chroma_format needs to be 1: 420");
    }

    _progressive_sequence = (v >> 19) & 1;
    _profile_and_level_indication = v >> 20;
    v = _nextBit(16);
    _frame_rate_extension_d = v & 0x1F;
    _frame_rate_extension_n = (v >> 5) & 3;
    _low_delay = (v >> 7) & 1;
    vbv_ext = v >> 8;
    if (_profile_and_level_indication != 0x48 && _profile_and_level_indication != 0x58) {
        _Error("Unsupported profile/level");
    }

    _horizontal_size = (horiz_ext << 12) | (_horizontal_size & 0xFFF);
    _vertical_size = (vert_ext << 12) | (_vertical_size & 0xFFF);
    _bit_rate_value = _bit_rate_value + (bit_rate_ext << 18);
    _vbv_buffer_size_value = _vbv_buffer_size_value + (vbv_ext << 10);
}

void _sequenceDisplayExtension(void) {
    _video_format = _nextBit(3);
    if ((_color_description = _nextBit(1)) != 0) {
        _color_primaries = _nextBit(8);
        _transfer_characteristics = _nextBit(8);
        _matrix_coefficients = _nextBit(8);
    }

    _display_horizontal_size = _nextBit(14);
    _nextBit(1);
    _display_vertical_size = _nextBit(14);
}
