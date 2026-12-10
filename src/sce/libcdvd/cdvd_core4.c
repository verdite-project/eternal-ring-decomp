/* libcdvd.a: sceCdSyncS (0x001D9870..0x001D98D8). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern const char D_003575D0[];

int sceCdSyncS(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            printf(D_003575D0);
        }

        while (sceSifCheckStatRpc(&_sceCd_cd_scmd) != 0) {
            ;
        }

        return 0;
    }

    return sceSifCheckStatRpc(&_sceCd_cd_scmd);
}
