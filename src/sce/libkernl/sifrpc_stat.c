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

int sceSifCheckStatRpc(sceSifRpcClientData *cd) {
    SifRpcPkt *p = cd->pkt;

    if (p == 0) {
        goto ret0;
    }

    if (cd->pid != p->rpch.rpcId) {
        goto ret0;
    }

    if (p->rpch.recId & 1) {
        goto ret1;
    }

ret0:

    return 0;
ret1:

    return 1;
}
