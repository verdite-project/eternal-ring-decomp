/* libpad.a: scePadGetState (0x001D6810..0x001D68CC). */
#include <sifcmd.h>
#include "sdk/libpad.h"

typedef struct {
    int stat;
    int mode;
    int lock;
    void *dmaArea;
    unsigned char pad10[0x50];
} PadSlotWork;

extern PadSlotWork D_01B76950[2][8];

int scePadGetState(int port, int slot) {
    char *s0 = (char *)((PadSlotWork *)((unsigned int)(port * 0x300 + slot * 0x60) +
                                        (char *)D_01B76950))
                       ->dmaArea;
    int v0, v1, r;

    sceSifWriteBackDCache(s0, 0x100);
    v0 = *(int *)(s0 + 0x58);
    v1 = *(int *)(s0 + 0xD8);
    r = (v0 < v1);
    if (*(unsigned char *)(s0 + (r << 7) + 0x70) == 6 && scePadGetReqState(port, slot) == 2) {
        return 5;
    }

    return *(unsigned char *)(s0 + (r << 7) + 0x70);
}
