#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern MCState _mbcont;

int _skipMB0(int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *mb_type) {
    int ret = 1;

    _mbcont.rec[_mbcont.cur].skip = 1;
    _sp_dcr = 1;
    if (_picture_coding_type == 2) {
        PMV[1][0][1] = 0;
        PMV[1][0][0] = 0;
        PMV[0][0][1] = 0;
        PMV[0][0][0] = 0;
    }

    if (_picture_structure == 3) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        mv_field_sel[0][0] = mv_field_sel[0][1] = (_picture_structure == 2);
    }

    if (_picture_coding_type == 1) {
        _Error("skiped macroblock in I picure is not allowed");
        ret = 0;
    }

    *mb_type &= ~1;

    return ret;
}
