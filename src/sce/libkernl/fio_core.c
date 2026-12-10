/* libkernl.a(fio.o): sceClose (0x001D2D08..0x001D2DC0). */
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

int sceClose(unsigned int fd) {
    int *g = D_01B75B40;
    struct iob *iob = get_iob(fd);

    if (D_00351284 == 0) {
        return -1;
    }

    if (iob == 0 || iob->flag == 0) {
        return -9;
    }

    g[0] = iob->fd;
    if (sceSifCallRpc(&D_01B76150, 1, 0, g, 4, &D_01B75F80, 4, 0, 0) < 0) {
        return -1;
    }

    iob->flag = 0;

    return D_01B75F80;
}
