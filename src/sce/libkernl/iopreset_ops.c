/* libkernl.a(iopreset.o): sceSifIsAliveIop and sceSifSyncIop. */
#include <sifcmd.h>
#include <libkernl_internal.h>

int sceSifIsAliveIop(void) {
    int t = sceSifGetReg(4) & 0x10000;

    return t != 0;
}

int sceSifSyncIop(void) {
    if (sceSifGetReg(4) & 0x40000) {
        sceSifSetReg(4, 0x40000);
        sceTtyInit();

        return 1;
    }

    return 0;
}
