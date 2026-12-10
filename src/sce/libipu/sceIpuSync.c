/* libipu.a: sceIpuSync (0x001E2510). */
#include "sdk/eeregs.h"

int sceIpuSync(int mode, unsigned short timeout) {
    int r = 0;

    switch (mode) {
    case 0:
        while (*IPU_CTRL < 0) {
        }

        r = 0;
        break;
    case 1:
        r = (unsigned)*IPU_CTRL >> 31;
        break;
    }

    return r;
}
