#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

void _extrainfo(void) {
    while (_nextBit(1) != 0) {
        _flushBuf(8);
    }
}
