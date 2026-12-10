/* libmc.a member libmc.o: sceMcOpen (0x001E2E80..0x001E2F68). */
#include "sdk/sifrpc.h"
#include "sdk/libmc.h"
#include "sdk/string.h"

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
extern NameReq sceMcName;
extern int sceMcRdata[16];

int sceMcOpen(int port, int slot, char *name, int flags) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    strncpy(sceMcName.name, name, 0x3FF);
    sceMcName.port = port;
    sceMcName.flags = flags;
    sceMcName.slot = slot;
    sceMcName.name[0x3FF] = 0;
    ret = sceSifCallRpc(&sceMcClient, 2, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 2;
    }

    return ret;
}
