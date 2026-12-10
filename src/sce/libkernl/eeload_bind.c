/* libkernl.a(eeloadfile.o): _lf_bind (0x001D34D0..0x001D3578). */
#include "sdk/sifrpc.h"

extern int D_0035128C;
extern sceSifRpcClientData sceLfCd;

int _lf_bind(void) {
    int i;
    int r;
    int val;
    sceSifRpcClientData *cd;

    if (D_0035128C >= 0) {
        goto ret0;
    }

    cd = &sceLfCd;
loop:
    r = sceSifBindRpc(cd, 0x80000006, 0);
    if (r < 0) {
        return -1;
    }

    val = cd->serve;
    if (val == 0) {
        goto delay;
    }

    D_0035128C = 0;

    return 0;
delay:
    i = 0x100000;
    do {
        i--;
    } while (i != -1);

    goto loop;
ret0:

    return 0;
}
