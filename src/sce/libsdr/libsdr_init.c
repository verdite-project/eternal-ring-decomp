/* libsdr.a: sceSdRemoteInit (0x001E2788..0x001E284C). */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"

extern sceSifRpcClientData D_00351FA8;
extern const char D_00357CD0[];

int sceSdRemoteInit(void) {
    int i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_00351FA8, 0x80000701, 0) < 0) {
            printf(D_00357CD0);
            while (1) {
            }
        }

        i = 10000;
        while (--i != -1) {
        }

        if (D_00351FA8.serve != 0) {
            break;
        }
    }

    FlushCache(0);

    return 1;
}
