/* libmpeg.a(mpc.o): _copyrightExtension. */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _copyrightExtension(void) {
    _copyright_flag = _nextBit(1);
    _copyright_identifier = _nextBit(8);
    _original_or_copy = _nextBit(1);
    /* seven reserved bits, then the marker bit before each field */
    _nextBit(7);
    _nextBit(1);
    _copyright_number_1 = _nextBit(20);
    _nextBit(1);
    _copyright_number_2 = _nextBit(22);
    _nextBit(1);
    _copyright_number_3 = _nextBit(22);
}
