/* libgraph.a member graph001.o: sceGsResetGraph and sceGsGetGParam (0x001CE130..0x001CE280). */
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"

extern sceGsGParam D_00351220;

void sceGsResetGraph(short mode, short inter, short omode, short ffmd) {
    sceGsGParam *g;

    switch (mode) {
    case 0:
        g = sceGsGetGParam();
        *GS_CSR = 0x200;
        g->inter = inter;
        g->omode = omode;
        g->version = (*GS_CSR >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        g->ffmd = ffmd != 0;
        if (g->intcUsed != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, g->handler);
            g->intcUsed = 0;
            g->handler = 0;
        }

        SetGsCrt(inter & 1, omode & 0xFF, ffmd & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    }
}

sceGsGParam *sceGsGetGParam(void) {
    return &D_00351220;
}
