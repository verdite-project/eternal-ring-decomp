/* libmc.a: sceMcGetInfo (0x001E34A8..0x001E35F0). */
#include "sdk/sifrpc.h"
#include <sifcmd.h>

typedef struct {
    int fd;
    int port;
    int slot;
    int wantFormat;
    int wantFree;
    int wantType;
    void *addr;
    char *result;
} McInfoCmd;

extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern McInfoCmd sceMcCmd;
extern char D_01B7A7C0[0xC0];
extern int *sceMcInfoType;
extern int *sceMcInfoFree;
extern int *sceMcInfoFormat;
extern int sceMcRdata[16];

extern void mceGetInfoApdx(void *arg);

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format) {
    int r;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    sceMcCmd.port = port;
    sceMcCmd.slot = slot;
    sceMcCmd.result = D_01B7A7C0;
    if (type != 0) {
        sceMcCmd.wantType = 1;
    } else {
        sceMcCmd.wantType = 0;
    }

    if (free != 0) {
        sceMcCmd.wantFree = 1;
    } else {
        sceMcCmd.wantFree = 0;
    }

    if (format != 0) {
        sceMcCmd.wantFormat = 1;
    } else {
        sceMcCmd.wantFormat = 0;
    }

    sceMcInfoType = type;
    sceMcInfoFree = free;
    sceMcInfoFormat = format;
    sceSifWriteBackDCache(D_01B7A7C0, 0xC0);
    r = sceSifCallRpc(
            &sceMcClient, 1, 1, &sceMcCmd, 0x30, sceMcRdata, 4, mceGetInfoApdx, D_01B7A7C0);
    if (r == 0) {
        sceMcFunc = 1;
    }

    return r;
}
