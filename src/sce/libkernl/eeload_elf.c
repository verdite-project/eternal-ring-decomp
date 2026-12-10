/* libkernl.a(eeloadfile.o): sceSifLoadElfPart..sceSifGetIopAddr (0x001D3880..0x001D39B8). */
#include "sdk/sifrpc.h"

extern int _lf_bind(void);
extern int _sceSifLoadElfPart(void *name, int sec, int out, int rpcno);

extern sceSifRpcClientData sceLfCd;
extern char sceLfBuf[];

int sceSifLoadElfPart(void *name, int sec, int out) {
    return _sceSifLoadElfPart(name, sec, out, 1);
}

int sceSifLoadElf(void *name, int out) {
    return _sceSifLoadElfPart(name, (int)"all", out, 1);
}

int sceSifGetIopAddr(int addr, void *data, int type) {
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }

    if ((unsigned int)type >= 3) {
        return 0xFFFEFFFE;
    }

    *(int *)(sceLfBuf + 0) = addr;
    *(int *)(sceLfBuf + 4) = type;
    r = sceSifCallRpc(&sceLfCd, 3, 0, sceLfBuf, 0x20, sceLfBuf, 0x20, 0, 0);
    if (r < 0) {
        return 0xFFFEFFFF;
    }

    if (type == 0) {
        *(unsigned char *)data = *(unsigned char *)sceLfBuf;
    } else if (type == 1) {
        *(unsigned short *)data = *(unsigned short *)sceLfBuf;
    } else if (type == 2) {
        *(int *)data = *(int *)sceLfBuf;
    } else {
        return 0xFFFEFFFE;
    }

    return 0;
}
