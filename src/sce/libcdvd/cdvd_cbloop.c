/* libcdvd.a: cd_callback, _Cdvd_cbLoop (0x001D8090..0x001D8220). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern volatile int D_003513E0;
extern volatile int D_003513E8;
extern volatile int D_003513EC;
extern volatile int D_003513F0;
extern int D_0035141C;
extern volatile int D_00351424;
extern int sceCdCbThreadId;

void cd_callback(void *data) {
    sceCdCbfunc_num = *(int *)data;
    D_00351424 = sceCdCbfunc_num;
    if (D_003513F0 != 0 && sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;

        return;
    }

    iSignalSema(D_003513E0);
    if (sceCdCbThreadId != 0 && D_0035141C != 0) {
        iSignalSema(D_003513E8);
    } else {
        *(int *)&D_003513EC = 0;
    }

    sceCdCbfunc_num = 0;
}

void _Cdvd_cbLoop(void *arg) {
    while (1) {
        WaitSema(D_003513E8);
        if (sceCdCbfunc_num == 1) {
            D_003513EC = 0;
            ExitThread();
        }

        if (SCE_CD_debug > 0) {
            printf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", D_0035141C, D_00351424);
        }

        if (D_0035141C != 0 && D_00351424 != 0) {
            ((void (*)(int))D_0035141C)(D_00351424);
        }

        if (D_00351424 == 11) {
            PowerOffCB();
        }

        D_003513EC = 0;
    }
}
