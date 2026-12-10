#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

extern void (*D_00351E80[])(void);

void _extensionAndUserData(void) {
    int code;

    _nextStartCode();
    while ((code = _peepBit(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            unsigned int id;

            _flushBuf(32);
            id = _nextBit(4);
            id = id > 10 ? 0 : id;
            D_00351E80[id]();
            _nextStartCode();
        } else {
            _flushBuf(32);
            _nextStartCode();
        }
    }
}
