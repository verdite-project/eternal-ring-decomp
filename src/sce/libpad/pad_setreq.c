/* libpad.a: scePadSetReqState (0x001D6900..0x001D6978). */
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

int scePadSetReqState(int port, int slot, int state) {
    char *s0 = (char *)((PadSlotWork *)((unsigned int)(port * 0x300 + slot * 0x60) +
                                        (char *)D_01B76950))
                       ->dmaArea;
    int r;

    sceSifWriteBackDCache(s0, 0x100);
    r = (*(int *)(s0 + 0x58) < *(int *)(s0 + 0xD8));
    s0 += (r << 7);
    s0[0x71] = state;

    return 1;
}
