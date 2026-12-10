/* libkernl.a(filestub.o): sceOpen (0x001D2BB0..0x001D2D08). */
#include "sdk/sifrpc.h"

typedef struct {
    int fd;
    int flag;
    int pad[2];
} SceIob;

typedef struct {
    int flag;
    char name[0x400];
} FsOpenBuf;

extern int D_00351284;
extern FsOpenBuf D_01B75B40;
extern int D_01B75F80;
extern SceIob D_01B76050[16];
extern sceSifRpcClientData D_01B76150;

extern int sceFsInit(void);
extern SceIob *new_iob(void);

int sceOpen(const char *name, int flag) {
    SceIob *iob;
    FsOpenBuf *sbuf;
    int i;
    int res;

    sbuf = &D_01B75B40;
    if (D_00351284 == 0) {
        sceFsInit();
    }

    iob = new_iob();
    if (iob == 0) {
        return -0x13;
    }

    for (i = 0; i < 0x400; i++) {
        sbuf->name[i] = name[i];
        if (sbuf->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        sbuf->name[0x3FF] = 0;
        i = 0x3FF;
    }

    sbuf->flag = flag & 0xFFFFFFF;
    if (sceSifCallRpc(&D_01B76150, 0, 0, &D_01B75B40, i + 5, &D_01B75F80, 4, 0, 0) < 0) {
        return -1;
    }

    res = *(int *)((int)&D_01B75F80 | 0x20000000);
    if (res < 0) {
        iob->flag = 0;

        return res;
    }

    iob->fd = res;
    iob->flag |= flag;

    return iob - D_01B76050;
}
