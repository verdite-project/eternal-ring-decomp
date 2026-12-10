/* libkernl.a(fio.o): sceIoctl (0x001D31E0..0x001D3278). */
#include "sdk/sifrpc.h"
#include <libkernl_internal.h>

struct iob {
    int fd;
    unsigned int flag;
    int pad[2];
};

extern int D_00351284;
extern int D_01B75F80;
extern sceSifRpcClientData D_01B76150;

int sceIoctl(unsigned int fd, int request, void *argp) {
    struct iob *iob = get_iob(fd);
    unsigned int flag;
    volatile int result[1]; /* reserves the unused 16-byte stack frame slot */

    if (D_00351284 == 0) {
        return -1;
    }

    if (iob == 0 || (flag = iob->flag) == 0) {
        return -9;
    }

    if (request == 1) {
        if (sceSifCheckStatRpc(&D_01B76150) == 0) {
            *(int *)argp = 0;
        } else {
            *(int *)argp = request;
        }

        return 0;
    }

    if (flag & 0x8000) {
        return 0;
    }

    return D_01B75F80;
}
