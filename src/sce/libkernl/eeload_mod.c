/* libkernl.a(eeloadfile.o): _sceSifLoadModule (0x001D3590..0x001D376C). */
#include <string.h>

typedef struct {
    char v[0xFC];
} SceLfArgBuf;

typedef struct {
    unsigned int rpcd[10];
} sceSifRpcClientData;

extern int sceSifCallRpc(sceSifRpcClientData *bd, unsigned int fno, unsigned int mode,
                         void *send, int ssize, void *receive, int rsize,
                         void (*end_func)(void *), void *end_para);

extern int _lf_bind(void);
extern sceSifRpcClientData sceLfCd;
extern char sceLfBuf[0x200];
extern char D_01B76388[];

int _sceSifLoadModule(void *name, int arglen, int args, int rpcno)
{
    char *buf;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    strncpy(D_01B76388, (char *)name, 252);
    buf = D_01B76388 - 8;
    buf[0x103] = 0;
    if (args != 0) {
        if (arglen >= 0xFD) {
            *(SceLfArgBuf *)(buf + 0x104) = *(SceLfArgBuf *)args;
            *(int *)sceLfBuf = 0xFC;
        } else {
            memcpy(buf + 0x104, (char *)args, arglen);
            *(int *)buf = arglen;
        }
    } else {
        buf[0x104] = 0;
        *(int *)buf = 0;
    }
    if (sceSifCallRpc(&sceLfCd, rpcno, 0, sceLfBuf, 0x200, sceLfBuf, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return *(int *)sceLfBuf;
}
