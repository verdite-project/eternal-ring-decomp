/* libkernl.a(fio.o): sceLseek. */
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
extern sceSifRpcClientData D_01B76150;

int sceLseek(unsigned int fd, int offset, int whence) {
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
    g[1] = offset;
    g[2] = whence;
    mode = 0;
    if (iob->flag & 0x8000) {
        mode = 1;
    }

    if (sceSifCallRpc(&D_01B76150, 4, mode, g, 0xC, &D_01B75F80, 4, 0, 0) < 0) {
        return -1;
    }

    if (iob->flag & 0x8000) {
        return 0;
    }

    return D_01B75F80;
}
