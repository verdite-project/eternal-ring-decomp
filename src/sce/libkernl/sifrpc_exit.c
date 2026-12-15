#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

typedef struct {
    SifCmdHeader header;
    int recId;
    void *pktAddr;
    int rpcId;
} SifRpcPktHeader;

typedef struct {
    SifRpcPktHeader rpch;
    char body[36];
} SifRpcPkt;

extern int sceSifRpcInited;

void sceSifExitRpc(void) {
    sceSifExitCmd();
    sceSifRpcInited = 0;
}
