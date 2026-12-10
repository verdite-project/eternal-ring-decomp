#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern MCState _mbcont;

/* Decodes one macroblock's header (type, motion and DCT types, quantiser
 * scale, motion vectors), then starts the IPU block decode into the current
 * record's scratchpad area or marks the record skipped, and resets the
 * motion vector predictors as the picture type requires. */
int _decMB0(int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2], int mv_field_sel[2][2],
        int *dmvector) {
    int mv_count;
    int mv_format;
    int dmv;
    int mvscale;
    int cmd;
    int cmd2;
    int ptype;

    /* the picture type is read before IPU_CTRL, as retail orders the loads */
    ptype = _picture_coding_type;
    *IPU_CTRL = (*IPU_CTRL & 0xF8FFFFFF) | (ptype << 24);
    mb_type[0] = _ipuVdec(1);
    if (mb_type[0] == 0) {
        _Error("Invalid macroblock_type code: 0");
        _isError = 1;

        return 0;
    }

    if (mb_type[0] & 0xC) {
        if (_picture_structure == 3 && _frame_pred_frame_dct != 0) {
            motion_type[0] = 2;
        } else {
            motion_type[0] = _nextBit(2);
        }
    } else if ((mb_type[0] & 1) && _concealment_motion_vectors != 0) {
        motion_type[0] = _picture_structure == 3 ? 2 : 1;
    }

    if (_picture_structure == 3) {
        mv_count = motion_type[0] == 1 ? 2 : 1;
        mv_format = motion_type[0] == 2;
    } else {
        mv_count = motion_type[0] == 2 ? 2 : 1;
        mv_format = 0;
    }

    dmv = motion_type[0] == 3;
    mvscale = 0;
    if (mv_format == 0) {
        mvscale = _picture_structure == 3;
    }

    dct_type[0] = _picture_structure == 3 && _frame_pred_frame_dct == 0 && (mb_type[0] & 3) != 0
                          ? _nextBit(1)
                          : 0;
    if (mb_type[0] & 0x10) {
        _qscqsc = _nextBit(5);
    }

    if ((mb_type[0] & 8) || ((mb_type[0] & 1) && _concealment_motion_vectors != 0)) {
        if (_isMpeg2) {
            _motionVectors(PMV, dmvector, mv_field_sel, 0, mv_count, mv_format, _f_code[0][0] - 1,
                    _f_code[0][1] - 1, dmv, mvscale);
        } else {
            _motionVector(PMV[0][0], dmvector, _forward_f_code - 1, _forward_f_code - 1, 0, 0,
                    _full_pel_forward_vector);
        }
    }

    if (_isError) {
        return 0;
    }

    if (mb_type[0] & 4) {
        if (_isMpeg2) {
            _motionVectors(PMV, dmvector, mv_field_sel, 1, mv_count, mv_format, _f_code[1][0] - 1,
                    _f_code[1][1] - 1, 0, mvscale);
        } else {
            _motionVector(PMV[0][1], dmvector, _backward_f_code - 1, _backward_f_code - 1, 0, 0,
                    _full_pel_backward_vector);
        }
    }

    if (_isError) {
        return 0;
    }

    if ((mb_type[0] & 1) && _concealment_motion_vectors != 0) {
        _flushBuf(1);
    }

    if (mb_type[0] & 3) {
        /* the IPU's output goes to the record's scratchpad area, 0x30 quadwords */
        *D3_MADR = (_mbcont.rec[_mbcont.cur].ipuBuf & 0x0FFFFFFF) | 0x80000000;
        *D3_QWC = 0x30;
        *D3_CHCR = 0x100;
        _waitIpuIdle();
        cmd = ((mb_type[0] & 1) << 27) | (_qscqsc << 16);
        cmd2 = (_sp_dcr << 26) | 0x20000000;
        _sendIpuCommand(cmd | cmd2 | (dct_type[0] << 25));
    } else {
        _mbcont.rec[_mbcont.cur].skip = 1;
    }

    _sp_dcr = 0;
    if (_isError) {
        return 0;
    }

    if ((mb_type[0] & 1) == 0) {
        _sp_dcr = 1;
    }

    if ((mb_type[0] & 1) && _concealment_motion_vectors == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }

    if (_picture_coding_type == 2 && (mb_type[0] & 9) == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (_picture_structure == 3) {
            motion_type[0] = 2;
        } else {
            motion_type[0] = 1;
            mv_field_sel[0][0] = _picture_structure == 2;
        }
    }

    return 1;
}
