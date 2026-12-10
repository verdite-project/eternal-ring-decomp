/* libpad.a: scePadGetDmaStr (0x001D6700..0x001D6760). */
#include "sdk/eekernel.h"
#include "sdk/libpad.h"

typedef struct {
    int stat;
    int mode;
    int lock;
    void *dmaArea;
    unsigned char pad10[0x50];
} PadSlotWork;

extern PadSlotWork D_01B76950[2][8];

void *scePadGetDmaStr(int port, int slot) {
    char *s0 = (char *)((PadSlotWork *)((unsigned int)(port * 0x300 + slot * 0x60) +
                                        (char *)D_01B76950))
                       ->dmaArea;
    int v0, v1, r;

    SyncDCache(s0, s0 + 0x100);
    v0 = *(int *)(s0 + 0x58);
    v1 = *(int *)(s0 + 0xD8);
    r = (v0 < v1);

    return s0 + (r << 7);
}
