/* libcdvd.a: sceCdReadChain (0x001D8C38..0x001D8F10). */
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

/* the SDK's chain entry: a run of sectors read to a buffer; bit 0 of radr marks an IOP address */
typedef struct {
    unsigned int sectors;
    unsigned int radr;
} sceCdRChain;

/* the read-chain request: up to 64 entries plus the terminating entry of -1 words */
typedef struct {
    unsigned int chain[195];
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
    int *cur_pos;
} CdReadChainCmd;

extern int ncmd_prechk(int cmd);
extern void cd_callback(void *data);

extern volatile int D_003513E0;
extern volatile int D_003513EC;
extern sceSifRpcClientData D_01B77300;
extern CdReadChainCmd D_01B77480;
extern int D_01B777C0;

int sceCdReadChain(sceCdRChain *tag, sceCdRMode *mode) {
    int i;
    int n;
    int size;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }

    if (ncmd_prechk(3) == 0) {
        return 0;
    }

    if (SCE_CD_debug > 0) {
        printf("call CdReadChain cmd 0\n");
    }

    /* the chain is copied word by word, walking tag itself; up to 64 entries */
    for (i = 0; i < 192 && *(unsigned int *)tag != 0xFFFFFFFF;
            i++, tag = (sceCdRChain *)((unsigned int *)tag + 1)) {
        D_01B77480.chain[i] = *(unsigned int *)tag;
    }

    n = i / 3 * 3;
    D_01B77480.chain[n] = 0xFFFFFFFF;
    D_01B77480.chain[n + 1] = 0xFFFFFFFF;
    D_01B77480.chain[n + 2] = 0xFFFFFFFF;
    D_01B77480.trycount = mode->trycount;
    D_01B77480.spindlctrl = mode->spindlctrl;
    D_01B77480.datapattern = mode->datapattern;
    D_01B77480.cur_pos = &D_01B777C0;
    switch (mode->datapattern) {
    case 1:
        size = 2328;
        break;
    case 2:
        size = 2340;
        break;
    case 0:
        size = 2048;
        break;
    default: /* kept apart from case 0: the extra set orders the register allocation */
        size = 2048;
        break;
    }

    D_01B777C0 = 0;
    if (SCE_CD_debug > 0) {
        printf("call CdReadChain cmd 1\n");
    }

    for (i = 1; i < n; i += 3) {
        if ((D_01B77480.chain[i + 1] & 1) == 0) {
            if (SCE_CD_debug > 0) {
                printf("sceSifWriteBackDCache addr= 0x%08x size= %d\n", D_01B77480.chain[i + 1],
                        D_01B77480.chain[i] * size);
            }

            sceSifWriteBackDCache((void *)D_01B77480.chain[i + 1], D_01B77480.chain[i] * size);
        }
    }

    sceSifWriteBackDCache(&D_01B77480, 0x18);
    sceSifWriteBackDCache(&D_01B777C0, 4);
    if (SCE_CD_debug > 0) {
        printf("call CdReadChain cmd 2\n");
    }

    sceCdCbfunc_num = 1;
    D_003513EC = 1;
    if (sceSifCallRpc(&D_01B77300, 15, 1, &D_01B77480, sizeof(CdReadChainCmd), 0, 0, cd_callback,
                (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        D_003513EC = 0;
        SignalSema(D_003513E0);

        return 0;
    }

    if (SCE_CD_debug > 0) {
        printf("cdread end\n");
    }

    SignalSema(D_003513E0);

    return 1;
}
