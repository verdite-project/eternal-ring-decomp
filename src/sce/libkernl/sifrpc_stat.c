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

typedef struct {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    unsigned char *rdata_table;
    int rdata_table_len;
    unsigned char *client_table;
    int client_table_len;
    int rdata_table_idx;
    sceSifQueueData *active_queue;
} SifRpcData;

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
