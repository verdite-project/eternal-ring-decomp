/* libdma.a: sceDmaSync, sceDmaWatch. */
#include "sdk/stdio.h"
#include "sdk/libdma.h"

extern const char D_00357230[];

int sceDmaSync(DmaChan *ch, int mode, int n) {
    int v;
    int t;

    if (mode == 1) {
        return ((unsigned int)ch->chcr >> 8) & 1;
    }

    if (n == 0) {
        n = 0x1000000;
    }

    while (ch->chcr & 0x100) {
        if (--n < 0) {
            printf(D_00357230);
            v = ch->chcr;
            if (((unsigned int)v >> 8) & 1) {
                do {
                    t = v & ~0x100;
                    v = t;
                } while (((unsigned int)v >> 8) & 1);

                ch->chcr = t;
            }
        }
    }

    return 0;
}

int sceDmaWatch(DmaChan *ch, unsigned int addr, int mode, int n) {
    int v;
    int t;

    if (mode == 1) {
        return *(volatile unsigned int *)&ch->madr < addr;
    }

    if (n == 0) {
        n = 0x1000000;
    }

    while (*(volatile unsigned int *)&ch->madr < addr) {
        if (--n < 0) {
            printf(D_00357230);
            v = ch->chcr;
            if (((unsigned int)v >> 8) & 1) {
                do {
                    t = v & ~0x100;
                    v = t;
                } while (((unsigned int)v >> 8) & 1);

                ch->chcr = t;
            }
        }
    }

    return 0;
}
