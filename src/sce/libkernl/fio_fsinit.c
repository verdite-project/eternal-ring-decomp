/* libkernl.a(filestub.o): sceFsInit (0x001D2AB8..0x001D2BA0). */
#include "sdk/sifrpc.h"
#include <sifcmd.h>

typedef struct {
    int fd;
    int flag;
    int pad[2];
} SceIob;

extern int D_00351284;
extern char D_01B75FC0[0x90];
extern SceIob D_01B76050[16];
extern sceSifRpcClientData D_01B76150;

int sceFsInit(void) {
    SceIob *p;
    SceIob *end;
    int i;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&D_01B76150, 0x80000001, 0) < 0) {
            return -1;
        }

        if (D_01B76150.serve != 0) {
            break;
        }

        for (i = 0x100000; --i != -1;) {
        }
    }

    p = D_01B76050;
    end = (SceIob *)((char *)p + 0x100);
    while (p < end) {
        p->flag = 0;
        p++;
    }

    sceSifWriteBackDCache(D_01B75FC0, 0x40);
    D_00351284 = 1;

    return 0;
}
