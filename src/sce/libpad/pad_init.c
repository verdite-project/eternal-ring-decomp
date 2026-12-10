/* libpad.a: scePadInit (0x001D6308..0x001D6418). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"

extern int scePadInited;
extern sceSifRpcClientData scePadClient[2];
extern const char D_00357370[];

extern int scePadGetModVersion(void);
extern int scePadInit2(int);

int scePadInit(int mode) {
    int i;

    scePadInited = 1;
    while (1) {
        sceSifBindRpc(&scePadClient[0], 0x80000100, 0);
        if (scePadClient[0].serve != 0) {
            break;
        }

        i = 0x10000;
        while (--i != -1) {
        }
    }

    while (1) {
        sceSifBindRpc(&scePadClient[1], 0x80000101, 0);
        if (scePadClient[1].serve != 0) {
            break;
        }

        i = 0x10000;
        while (--i != -1) {
        }
    }

    if (scePadGetModVersion() < 0x204) {
        printf(D_00357370);

        return 0;
    }

    return scePadInit2(mode);
}
