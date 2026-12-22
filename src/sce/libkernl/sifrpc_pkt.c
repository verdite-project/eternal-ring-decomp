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

void _sceRpcFreePacket(void *pkt) {
    SifRpcPkt *p = pkt;

    p->rpch.rpcId = 0;
    p->rpch.recId &= 0xFFFFFFFE;
}

void *_sceRpcGetFPacket(SifRpcData *rd) {
    int rem = rd->rdata_table_idx % rd->rdata_table_len;
    void *ret = rd->rdata_table + rem * 64;

    rd->rdata_table_idx = rem + 1;

    return ret;
}

void *_sceRpcGetFPacket2(SifRpcData *rd, int rid) {
    if (rid < 0) {
        goto err;
    }

    if (rid < rd->client_table_len) {
        goto elem;
    }

err:

    return _sceRpcGetFPacket(rd);
elem:

    return rd->client_table + rid * 64;
}
