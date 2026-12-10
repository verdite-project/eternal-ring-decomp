/* libmc.a member libmc.o: sceMcChdir..sceMcGetEntSpace (0x001E3760..0x001E3DE0). */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include "sdk/libmc.h"
#include "sdk/string.h"

typedef union {
    sceMcTblGetDir info;
    struct {
        char pad[0x20];
        char name[0x20];
    } rename;
} AuxReq;

typedef struct {
    int port;
    int slot;
    int flags;
    int maxent;
    void *data;
    char name[0x400];
} NameReq;

extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern AuxReq sceMcAux;
extern int sceMcCmd[12];
extern NameReq sceMcName;
extern char sceMcPwd[0x400];
extern char sceMcRdata[0x40];

extern void mceStorePwd(void *pwd);
int sceMcSetFileInfo(int port, int slot, char *name, sceMcTblGetDir *info, int flags);
int sceMcRename(int port, int slot, char *org, char *newname);
int sceMcGetEntSpace(int port, int slot, char *path);

int sceMcChdir(int port, int slot, char *name, char *pwd) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcName.port = port;
    sceMcName.slot = slot;
    sceMcName.data = sceMcPwd;
    strncpy(sceMcName.name, name, 0x3FF);
    sceMcName.name[0x3FF] = 0;
    sceSifWriteBackDCache(sceMcPwd, 0x400);
    ret = sceSifCallRpc(&sceMcClient, 0xC, 1, &sceMcName, 0x414, sceMcRdata, 4, mceStorePwd, pwd);
    if (ret == 0) {
        sceMcFunc = 0xC;
    }

    return ret;
}

int sceMcFormat(int port, int slot) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcCmd[1] = port;
    sceMcCmd[2] = slot;
    ret = sceSifCallRpc(&sceMcClient, 0x10, 1, sceMcCmd, 0x30, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0x10;
    }

    return ret;
}

int sceMcDelete(int port, int slot, char *name) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    strncpy(sceMcName.name, name, 0x3FF);
    sceMcName.port = port;
    sceMcName.slot = slot;
    sceMcName.name[0x3FF] = 0;
    sceMcName.flags = 0;
    ret = sceSifCallRpc(&sceMcClient, 0xF, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0xF;
    }

    return ret;
}

int sceMcFlush(int fd) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcCmd[0] = fd;
    ret = sceSifCallRpc(&sceMcClient, 0xA, 1, sceMcCmd, 0x30, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0xA;
    }

    return ret;
}

int sceMcSetFileInfo(int port, int slot, char *name, sceMcTblGetDir *info, int flags) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    flags &= 7;
    sceMcName.port = port;
    sceMcName.slot = slot;
    sceMcName.flags = flags;
    sceMcAux.info = *info;
    sceMcName.data = &sceMcAux;
    strncpy(sceMcName.name, name, 0x3FF);
    sceMcName.name[0x3FF] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&sceMcClient, 0xE, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0xE;
    }

    return ret;
}

int sceMcRename(int port, int slot, char *org, char *newname) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcName.port = port;
    sceMcName.slot = slot;
    sceMcName.flags = 0x10;
    strncpy(sceMcName.name, org, 0x3FF);
    sceMcName.name[0x3FF] = 0;
    strncpy(sceMcAux.rename.name, newname, 0x20);
    sceMcAux.rename.name[0x1F] = 0;
    sceMcName.data = &sceMcAux;
    FlushCache(0);
    ret = sceSifCallRpc(&sceMcClient, 0xE, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0x13;
    }

    return ret;
}

int sceMcUnformat(int port, int slot) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcCmd[1] = port;
    sceMcCmd[2] = slot;
    ret = sceSifCallRpc(&sceMcClient, 0x11, 1, sceMcCmd, 0x30, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0x11;
    }

    return ret;
}

int sceMcGetEntSpace(int port, int slot, char *path) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcName.port = port;
    sceMcName.slot = slot;
    strncpy(sceMcName.name, path, 0x3FF);
    sceMcName.name[0x3FF] = 0;
    ret = sceSifCallRpc(&sceMcClient, 0x12, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0x12;
    }

    return ret;
}
