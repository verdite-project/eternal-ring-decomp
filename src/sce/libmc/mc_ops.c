/* libmc.a member libmc.o: sceMcGetDir (0x001E35F0..0x001E36D8). */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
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
extern char sceMcRdata[0x40];

int sceMcGetDir(int port, int slot, char *name, int flags, int nblk, sceMcTblGetDir *table) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcName.port = port;
    sceMcName.slot = slot;
    sceMcName.flags = flags;
    sceMcName.maxent = nblk;
    sceMcName.data = table;
    strncpy(sceMcName.name, name, 0x3FF);
    sceMcName.name[0x3FF] = 0;
    sceSifWriteBackDCache(table, nblk << 6);
    ret = sceSifCallRpc(&sceMcClient, 0xD, 1, &sceMcName, 0x414, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 0xD;
    }

    return ret;
}
