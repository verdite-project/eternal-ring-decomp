#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

extern MCState _mbcont;

void _extrainfo(void) {
    while (_nextBit(1) != 0) {
        _flushBuf(8);
    }
}
