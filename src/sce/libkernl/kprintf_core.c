/* libkernl.a(kprintf.o): kputchar, deci2Putchar (0x001D1198..0x001D1280). */
#include <libkernl_internal.h>

extern int D_00351278;
extern char D_01B74280[128];

int kputchar(int c) {
    unsigned int base;

    do {
        base = 0x10000000;
    } while (*(volatile unsigned int *)(base | 0xF130) & 0x8000);

    *(unsigned char *)(base | 0xF180) = c;

    return c;
}

void deci2Putchar(int c) {
    if (D_00351278 >= 0x7E) {
        D_00351278 = 0;
        D_01B74280[0x7F] = 0;
        kputs(D_01B74280);
    }

    if (c == 0xA) {
        D_01B74280[D_00351278] = c;
        D_01B74280[D_00351278 + 1] = 0;
        D_00351278 = 0;
        kputs(D_01B74280);
    } else {
        D_01B74280[D_00351278++] = c;
    }
}
