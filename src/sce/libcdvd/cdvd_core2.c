/* libcdvd.a: sceCdNcmdDiskReady..sceCdGetReadPos (0x001D8B70..0x001D8C38). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <libcdvd_internal.h>

extern int ncmd_prechk(int cmd);

extern volatile int D_003513E0;
extern int D_01B77080[];
extern sceSifRpcClientData D_01B77300;
extern int D_01B777C0;

int sceCdNcmdDiskReady(void) {
    if (ncmd_prechk(2) == 0) {
        return 0;
    }

    if (sceSifCallRpc(&D_01B77300, 0xE, 0, 0, 0, D_01B77080, 4, 0, 0) < 0) {
        SignalSema(D_003513E0);

        return 0;
    }

    SignalSema(D_003513E0);

    return *(int *)((int)D_01B77080 | 0x20000000);
}

int sceCdGetReadPos(void) {
    if (sceCdCbfunc_num == 1) {
        return *(int *)((int)&D_01B777C0 | 0x20000000);
    }

    return 0;
}
