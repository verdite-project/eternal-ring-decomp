#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern MCState _mbcont;

int _slice0(int frame, int total) {
    int PMV[2][2][2];
    int mv_field_sel[2][2];
    int dmvector[4];
    int mba;
    int n;
    int mb_type;
    int motion_type;
    int dct_type;
    int r;

    mba = 0;
    n = 0;
    r = _sliceA0(total, &mba, &n, PMV);
    if (r != 0) {
        return r;
    }

    _isError = 0;
    for (;;) {
        if (mba >= total) {
            return 0;
        }

        _mbcont.rec[_mbcont.cur].skip = 0;
        if (_waitBdecOut() == 0) {
            return 2;
        }

        if (n == 0) {
            if (_peepBit(0x17) == 0 || _isError != 0) {
                _isError = 0;

                return 3;
            }

            n = _mbAddressIncrement();
            if (_isError != 0) {
                _isError = 0;

                return 1;
            }
        }

        if (mba >= total) {
            _Error("Too many macroblocks in picture");

            return 2;
        }

        if (n == 1) {
            if (_decMB0(&mb_type, &motion_type, &dct_type, PMV, mv_field_sel, dmvector) == 0) {
                _isError = 0;

                return 1;
            }
        } else {
            if (_skipMB0(PMV, &motion_type, mv_field_sel, &mb_type) == 0) {
                _isError = 0;

                return 2;
            }
        }

        if (_motionComp0(mba, n, mb_type, motion_type, PMV, mv_field_sel, dmvector) == 0) {
            _isError = 0;

            return 2;
        }

        if (mba != 0) {
            _doMC(_mbcont.cur ^ 1);
        }

        mba = mba + 1;
        _mbcont.cur = _mbcont.cur ^ 1;
        n = n - 1;
    }
}
