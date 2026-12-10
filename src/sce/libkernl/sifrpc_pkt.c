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
