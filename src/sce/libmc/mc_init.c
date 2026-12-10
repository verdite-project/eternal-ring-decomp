/* libmc.a: sceMcInit (0x001E2D00..0x001E2E58). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"

extern sceSifRpcClientData sceMcClient;
extern int sceMcCmd[12];
extern int sceMcRdata[16];
extern const char D_00357D48[];
extern const char D_00357D60[];
extern const char D_00357D88[];

int sceMcInit(void) {
    int i;
    int r;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&sceMcClient, 0x80000400, 0) < 0) {
            printf(D_00357D48);
            while (1) {
            }
        }

        if (sceMcClient.serve != 0) {
            break;
        }

        i = 0x100000;
        while (--i != 0) {
        }
    }

    r = sceSifCallRpc(&sceMcClient, 0xFE, 0, sceMcCmd, 0x30, sceMcRdata, 0xC, 0, 0);
    if (r < 0) {
        sceMcClient.serve = 0;

        return r - 0x64;
    }

    if (sceMcRdata[1] < 0x205) {
        printf(D_00357D60);
        sceMcClient.serve = 0;

        return -0x78;
    }

    if (sceMcRdata[2] < 0x206) {
        printf(D_00357D88);
        sceMcClient.serve = 0;

        return -0x79;
    }

    return sceMcRdata[0];
}
