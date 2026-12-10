/* libmc.a member libmc.o: sceMcClose and sceMcSeek (0x001E2FA0..0x001E30C0). */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include "sdk/libmc.h"
#include "sdk/string.h"

extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern char sceMcCmd[0x30];
extern char sceMcRdata[0x40];

int sceMcClose(int fd) {
    int ret;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    *(int *)sceMcCmd = fd;
    ret = sceSifCallRpc(&sceMcClient, 3, 1, sceMcCmd, 0x30, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 3;
    }

    return ret;
}

int sceMcSeek(int fd, int offset, int origin) {
    int ret;
    int *cmd;

    if (sceMcFunc != 0) {
        return sceMcFunc;
    }

    if (!sceMcClient.serve) {
        return -0x64;
    }

    cmd = (int *)sceMcCmd;
    cmd[0] = fd;
    cmd[4] = offset;
    cmd[5] = origin;
    ret = sceSifCallRpc(&sceMcClient, 4, 1, cmd, 0x30, sceMcRdata, 4, 0, 0);
    if (ret == 0) {
        sceMcFunc = 4;
    }

    return ret;
}
