/* libmc.a member libmc.o: sceMcRead (0x001E3150..0x001E3228). */
#include "sdk/sifrpc.h"
#include "sdk/libmc.h"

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
extern char sceMcCmd[0x30];
extern char D_01B7A7C0[0xC0];
extern char sceMcRdata[0x40];

extern void mceIntrReadFixAlign(void *arg);

int sceMcRead(int fd, void *buf, int len) {
    int r;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (sceMcClient.serve == 0) {
        return -0x64;
    }

    *(int *)sceMcCmd = fd;
    ((McCmd *)sceMcCmd)->addr = buf;
    *(int *)(sceMcCmd + 0xC) = len;
    ((McCmd *)sceMcCmd)->recv = D_01B7A7C0;
    sceSifWriteBackDCache(buf, len);
    sceSifWriteBackDCache(D_01B7A7C0, 0xC0);
    r = sceSifCallRpc(
            &sceMcClient, 5, 1, sceMcCmd, 0x30, sceMcRdata, 4, mceIntrReadFixAlign, D_01B7A7C0);
    if (r == 0) {
        sceMcFunc = 5;
    }

    return r;
}
