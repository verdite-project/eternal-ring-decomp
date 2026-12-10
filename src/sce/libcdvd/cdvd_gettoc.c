/* libcdvd.a: sceCdGetToc (0x001D9228..0x001D9498). */
#include "sdk/eekernel.h"
#include "sdk/string.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int ncmd_prechk(int cmd);

extern volatile int D_003513E0;
extern sceSifRpcClientData D_01B77300;
extern int D_01B77080[];
extern int D_01B777D0[];
extern unsigned char D_01B77800[];

int sceCdGetToc(unsigned char *toc) {
    int ret;

    if (ncmd_prechk(8) == 0) {
        return 0;
    }

    D_01B777D0[0] = (int)D_01B77800;
    sceSifWriteBackDCache(D_01B77800, 0x810);
    sceSifWriteBackDCache(D_01B777D0, 0xC);
    sceCdCbfunc_num = 3;
    if (sceSifCallRpc(&D_01B77300, 4, 0, D_01B777D0, 0xC, D_01B77080, 8, 0, 0) < 0) {
        sceCdCbfunc_num = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    sceCdCbfunc_num = 0;
    ret = D_01B77080[0];
    if (D_01B77080[1] == 0) {
        memcpy(toc, (void *)((unsigned int)D_01B77800 | 0x20000000), 1024);
    } else {
        memcpy(toc, (void *)((unsigned int)D_01B77800 | 0x20000000), 2064);
    }

    SignalSema(D_003513E0);

    return ret;
}
