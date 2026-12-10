/* libkernl.a(sifrpc.o): sceSifBindRpc (0x001D21F8..0x001D23A8). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>

typedef struct {
    SifCmdHeader header;
    int recId;
    void *pktAddr;
    int rpcId;
    sceSifRpcClientData *client;
    unsigned int server;
} SifRpcBindPkt;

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

extern SifRpcData D_01B75B00;

extern void *_sceRpcGetPacket(SifRpcData *rd);

int sceSifBindRpc(sceSifRpcClientData *bd, unsigned int request, int mode) {
    SifRpcBindPkt *pkt;
    struct SemaParam sema;

    bd->command = 0;
    bd->serve = 0;
    pkt = _sceRpcGetPacket(&D_01B75B00);
    if (pkt == 0) {
        return -1;
    }

    bd->pkt = pkt;
    bd->pid = pkt->rpcId;
    pkt->pktAddr = pkt;
    pkt->client = bd;
    pkt->server = request;
    if ((mode & 1) == 0) {
        sema.maxCount = 1;
        sema.initCount = 0;
        bd->sema = CreateSema(&sema);
        if (bd->sema < 0) {
            return -3;
        }

        if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
            return -2;
        }

        WaitSema(bd->sema);
        DeleteSema(bd->sema);
    } else {
        bd->sema = -1;
        if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
            return -2;
        }
    }

    return 0;
}
