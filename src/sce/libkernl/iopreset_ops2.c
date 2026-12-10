/* libkernl.a(iopreset.o): sceSifSetIopAddr (0x001D39B8..0x001D3A98). */
#include "sdk/sifrpc.h"

extern int _lf_bind(void);

extern sceSifRpcClientData sceLfCd;
extern int sceLfBuf[128];

int sceSifSetIopAddr(int addr, void *val, int type) {
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }

    sceLfBuf[0] = addr;
    sceLfBuf[1] = type;
    if (type == 0) {
        *(unsigned char *)(sceLfBuf + 2) = *(unsigned char *)val;
    } else if (type == 1) {
        *(unsigned short *)(sceLfBuf + 2) = *(unsigned short *)val;
    } else if (type == 2) {
        sceLfBuf[2] = *(int *)val;
    } else {
        return 0xFFFEFFFE;
    }

    if (sceSifCallRpc(&sceLfCd, 2, 0, sceLfBuf, 0x20, sceLfBuf, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }

    return 0;
}
