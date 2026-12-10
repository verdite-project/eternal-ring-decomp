/* libkernl.a(iopreset.o): sceSifResetIop. */
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

/* aligned for the DMA; the alignment makes gcc write the header bitfields as a doubleword */
extern SifCmdResetData D_01B765C0 __attribute__((aligned(64)));

int sceSifResetIop(char *arg, int mode) {
    sceSifDmaData dma;
    int i;
    unsigned int addr;

    sceSifStopDma();
    addr = sceSifGetReg(0x80000000);
    D_01B765C0.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        D_01B765C0.arg[i] = arg[i];
    }

    D_01B765C0.arglen = i;
    D_01B765C0.header.dest = 0;
    D_01B765C0.header.cid = 0x80000003;
    D_01B765C0.header.dsize = 0;
    D_01B765C0.header.psize = sizeof(D_01B765C0);
    dma.src = (unsigned int)&D_01B765C0;
    dma.dest = addr;
    dma.size = sizeof(D_01B765C0);
    dma.u.attr = 0x44;
    sceSifWriteBackDCache(&D_01B765C0, sizeof(D_01B765C0));
    if (sceSifSetDma(&dma, 1) != 0) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);

        return 1;
    }

    return 0;
}
