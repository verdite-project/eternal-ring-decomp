#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern volatile int D_00351EF8;
extern volatile int D_00351F00[4];

int _ch3dmaCSC(int ca) {
    *D_STAT = 8;
    if (*D3_QWC != 0 || (*D3_CHCR & 0x100) != 0) {
        D_00351EF8 = 1;

        return 0;
    }

    if (D_00351F00[0] == 0) {
        *D3_MADR = D_00351F00[1];
        *D3_QWC = D_00351F00[2];
        *D3_CHCR = 0x100;
        *IPU_CMD = 0x70000000 | D_00351F00[3];
    }

    D_00351F00[0]++;
    __asm__ volatile("sync\n\tei");

    return 0;
}
