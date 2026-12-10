/* libkernl.a(fio.o): sceRead, sceWrite. */
#include "sdk/sifrpc.h"
#include <libkernl_internal.h>

struct iob {
    int fd;
    unsigned int flag;
    int pad[2];
};

extern int D_00351284;
extern int D_01B75B40[];
extern int D_01B75F80;
extern char D_01B75FC0[]; /* the reply fs_read_intr copies the unaligned ends from */
extern sceSifRpcClientData D_01B76150;

void fs_read_intr(void *arg);

int sceRead(unsigned int fd, void *buf, int nbyte) {
    int *g = D_01B75B40;
    struct iob *iob = get_iob(fd);
    int mode;

    if (D_00351284 == 0) {
        return -1;
    }

    if (iob == 0 || iob->flag == 0) {
        return -9;
    }

    g[0] = iob->fd;
    g[1] = (int)buf;
    g[2] = nbyte;
    g[3] = (int)D_01B75FC0;
    mode = 0;
    if (iob->flag & 0x8000) {
        mode = 1;
    }

    if ((iob->flag & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }

    sceSifWriteBackDCache(D_01B75FC0, 0x90);
    sceSifWriteBackDCache(g, 0x10);
    if (sceSifCallRpc(&D_01B76150, 2, mode, g, 0x10, &D_01B75F80, 4, fs_read_intr, D_01B75FC0) <
            0) {
        return -1;
    }

    if (iob->flag & 0x8000) {
        return 0;
    }

    return D_01B75F80;
}

int sceWrite(unsigned int fd, void *buf, int nbyte) {
    int *g = D_01B75B40;
    struct iob *iob = get_iob(fd);
    int mode = 0;
    int head;
    int i;
    char *dst;

    if (D_00351284 == 0) {
        return -1;
    }

    if (iob == 0 || iob->flag == 0) {
        return -9;
    }

    g[0] = iob->fd;
    g[2] = nbyte;
    g[1] = (int)buf;
    if (((unsigned int)buf & 0xF) == 0) {
        head = 0;
    } else {
        head = (unsigned int)buf / 16 * 16 + 16 - (unsigned int)buf;
    }

    if (nbyte < head) {
        head = nbyte;
    }

    if (iob->flag & 0x8000) {
        mode |= 1;
    }

    if ((iob->flag & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }

    buf = (void *)((unsigned int)buf | 0x20000000);
    g[3] = head;
    for (i = 0; i < head; i++) {
        dst = (char *)&g[4];
        dst[i] = ((char *)buf)[i];
    }

    if (sceSifCallRpc(&D_01B76150, 3, mode, D_01B75B40, 0x20, &D_01B75F80, 4, 0, 0) < 0) {
        return -1;
    }

    if (iob->flag & 0x8000) {
        return 0;
    }

    return D_01B75F80;
}
