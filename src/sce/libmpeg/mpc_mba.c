#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"

extern MCState _mbcont;

int _mbAddressIncrement(void) {
    int cont;
    int sum;
    unsigned int v;

    sum = 0;
    do {
        v = _ipuVdec(0);
        switch (v) {
        case 0x22:
            cont = 1;
            break;
        case 0x23:
            cont = 1;
            sum += 0x21;
            break;
        case 0: {
            int r = _peepBit(0xB);

            if ((_isMpeg2 != 0) && (r == 0xF)) {
                _flushBuf(0xB);
                cont = 1;
            } else {
                _Error1("Invalid macroblock_address_increment code(0x%08x)", v);
                _isError = 1;

                return 1;
            }
        } break;
        default:
            sum += v;
            cont = 0;
            break;
        }
    } while (cont);

    return sum;
}
