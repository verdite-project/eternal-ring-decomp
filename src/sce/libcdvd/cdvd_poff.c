/* libcdvd.a: PowerOffCB (0x001D85A0..0x001D8700). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int D_003513F4;
extern sceSifRpcClientData D_01B770E0;
extern int D_01B77108;

extern void cd_callback(void *data);

int PowerOffCB(void) {
    int i;
    int w;

    sceSifInitRpc(0);
    if (D_003513F4 < 0) {
        for (i = 0;;) {
            if (sceSifBindRpc(&D_01B770E0, 0x80000596, 0) < 0) {
                if (*(volatile int *)&SCE_CD_debug > 0) {
                    printf("Libcdvd bind err PowerOffCB\n");
                }

                for (w = 0x100000; --w != -1;) {
                }
            } else {
                if (D_01B770E0.serve != 0) {
                    D_003513F4 = 0;
                    break;
                }

                for (w = 0x100000; --w != -1;) {
                }

                if (i++ >= 17) {
                    return 0;
                }
            }
        }
    }

    D_01B77108 = 11;
    if (sceSifCallRpc(&D_01B770E0, 1, 1, 0, 0, 0, 0, cd_callback, &D_01B77108) < 0) {
        return 0;
    }

    return 1;
}
