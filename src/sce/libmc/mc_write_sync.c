/* libmc.a: sceMcWrite, sceMcSync (0x001E3228..0x001E3450). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>

typedef struct {
    int fd;
    int port;
    int slot;
    int size;
    int offset;
    unsigned int headLen;
    void *addr;
    void *recv;
    char head[16];
} McCmd;

extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern McCmd sceMcCmd;
extern int sceMcRdata[16];

int sceMcWrite(int fd, void *buf, int len) {
    int n;
    unsigned int i;
    int r;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcCmd.fd = fd;
    if (len < 0x11) {
        sceMcCmd.headLen = len;
        sceMcCmd.size = 0;
        sceMcCmd.addr = 0;
    } else {
        n = (int)(((((unsigned int)buf - 1) & 0xFFFFFFF0) + 0x10) - (unsigned int)buf);
        sceMcCmd.headLen = n;
        sceMcCmd.size = len - n;
        sceMcCmd.addr = (char *)buf + n;
    }

    for (i = 0; i < sceMcCmd.headLen; i++) {
        sceMcCmd.head[i] = ((char *)buf)[i];
    }

    FlushCache(0);
    r = sceSifCallRpc(&sceMcClient, 6, 1, &sceMcCmd, 0x30, sceMcRdata, 4, 0, 0);
    if (r == 0) {
        sceMcFunc = 6;
    }

    return r;
}

int sceMcSync(int mode, int *cmd, int *result) {
    int r;
    int i;

    if (sceMcFunc == 0) {
        return -1;
    }

    r = sceSifCheckStatRpc(&sceMcClient);
    if (mode == 0 && r != 0) {
        while (sceSifCheckStatRpc(&sceMcClient) != 0) {
            i = 100000;
            while (--i != 0) {
            }
        }

        r = 0;
    }

    r = (r == 0);
    if (cmd != 0) {
        *cmd = sceMcFunc;
    }

    if (r != 0) {
        sceMcFunc = 0;
        if (result != 0) {
            *result = sceMcRdata[0];
        }
    }

    return r;
}
