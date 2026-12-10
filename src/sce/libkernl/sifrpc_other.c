/* libkernl.a(sifrpc.o): sceSifGetOtherData (0x001D1FC0..0x001D21F8). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>

typedef struct {
    SifCmdHeader header;
    int recId;
    void *pktAddr;
    int rpcId;
    sceSifReceiveData *recv;
    void *src;
    void *dest;
    int size;
} SifRpcOtherDataPkt;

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

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode) {
    SifRpcOtherDataPkt *pkt;
    struct SemaParam sema;

    pkt = _sceRpcGetPacket(&D_01B75B00);
    if (pkt == 0) {
        return -1;
    }

    rd->pkt = pkt;
    rd->pid = pkt->rpcId;
    pkt->src = src;
    pkt->dest = dest;
    pkt->size = size;
    pkt->pktAddr = pkt;
    pkt->recv = rd;
    if ((mode & 1) == 0) {
        sema.maxCount = 1;
        sema.initCount = 0;
        rd->sema = CreateSema(&sema);
        if (rd->sema < 0) {
            return -3;
        }

        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            return -2;
        }

        WaitSema(rd->sema);
        DeleteSema(rd->sema);
    } else {
        rd->sema = -1;
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            return -2;
        }
    }

    return 0;
}
