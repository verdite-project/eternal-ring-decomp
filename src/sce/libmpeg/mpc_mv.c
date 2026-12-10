#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

void _decode_motion_vector(int *pred, int r_size, int motion_code, int motion_r, int full_pel) {
    int lim = 16 << r_size;
    int vec = full_pel ? (*pred >> 1) : *pred;

    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_r + 1;
        if (vec >= lim) {
            vec -= lim + lim;
        }
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_r + 1;
        if (vec < -lim) {
            vec += lim + lim;
        }
    }

    *pred = full_pel ? vec * 2 : vec;
}

void _motionVectors(int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s, int mv_count,
        int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale) {
    if (mv_count == 1) {
        if (mv_format == 0 && dmv == 0) {
            mv_field_sel[1][s] = mv_field_sel[0][s] = _nextBit(1);
        }

        _motionVector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        mv_field_sel[0][s] = _nextBit(1);
        _motionVector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        mv_field_sel[1][s] = _nextBit(1);
        _motionVector(PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

void _motionVector(
        int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale, int full_pel) {
    int motion_code;
    int motion_r;

    motion_code = _ipuVdec(2);
    if (h_r_size == 0) {
        goto c1z;
    }

    if (motion_code == 0) {
        motion_r = 0;
        goto c1c;
    }

    motion_r = _nextBit(h_r_size);
    goto c1c;
c1z:
    motion_r = 0;
c1c:
    _decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_r, full_pel);
    if (dmv != 0) {
        dmvector[0] = _dmVector();
    }

    motion_code = _ipuVdec(2);
    if (v_r_size == 0) {
        goto c2z;
    }

    if (motion_code == 0) {
        motion_r = 0;
        goto c2c;
    }

    motion_r = _nextBit(v_r_size);
    goto c2c;
c2z:
    motion_r = 0;
c2c:
    if (mvscale != 0) {
        PMV[1] = PMV[1] >> 1;
    }

    _decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_r, full_pel);
    if (mvscale != 0) {
        PMV[1] = PMV[1] * 2;
    }

    if (dmv != 0) {
        dmvector[1] = _dmVector();
    }
}

/* whether the top of the bit buffer is stale after each IPU command, by the
 * command's opcode (cmd >> 28) */
int mpcTop32Dirty[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 }; /* derived name */

void _sendIpuCommand(unsigned int cmd) {
    *IPU_CMD = cmd;
    _isTop32dirty = mpcTop32Dirty[cmd >> 28];
}

void _waitIpuIdle(void) {
    int n = 0;

    /* the IPU control register the hardware clears when the decode retires */
    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            n = 0;
        }
    }
}

long long _waitIpuIdle64(void) {
    long long v;
    int n = 0;

    /* the 64 bit IPU command register: the top bit stays set while the
     * command is running, and 0x4000 of the control register at 0x10002010
     * is the error the decoder gives up on */
    while ((v = *(volatile long long *)IPU_CMD) < 0 && (*IPU_CTRL & 0x4000) == 0) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(_theSceMpeg);
            n = 0;
        }
    }

    return v;
}
