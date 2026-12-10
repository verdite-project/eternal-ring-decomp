/* libcdvd.a: sceCdSync (0x001D97C8..0x001D9870). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern volatile int D_003513EC;
extern sceSifRpcClientData D_01B77300;

int sceCdSync(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            printf("N cmd wait\n");
        }

        while (D_003513EC != 0 || sceSifCheckStatRpc(&D_01B77300) != 0) {
            ;
        }

        return 0;
    }

    if (D_003513EC != 0 || sceSifCheckStatRpc(&D_01B77300) != 0) {
        return 1;
    }

    return 0;
}
