#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

int _sliceA0(int total, int *mba, int *inc, int PMV[2][2][2]) {
    int id;
    int m;
    int n;

    _isError = 0;
    _nextStartCode();
    id = _peepBit(0x20);
    if ((unsigned int)(id - 0x101) >= 0xAF) {
        _Error1("slice_start_code(0x%08x) out of range", id);

        return 2;
    }

    _flushBuf(0x20);
    m = _sliceB();
    n = _mbAddressIncrement();
    *inc = n;
    if (_isError != 0) {
        _Error("_sliceA0(): error happens");

        return 1;
    }

    *mba = ((((m << 7) + (id & 0xFF)) - 1) * _widthMB + n) - 1;
    *inc = 1;
    _sp_dcr = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;

    return 0;
}
