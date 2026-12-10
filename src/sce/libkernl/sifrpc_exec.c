/* libkernl.a(sifrpc.o): sceSifExecRequest. */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

#define DI()                                                                  \
    do {                                                                      \
        unsigned int _st;                                                     \
        do {                                                                  \
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(_st)); \
        } while (_st & 0x10000);                                              \
    } while (0)

#define EI() __asm__ __volatile__("ei" : : : "memory")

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

typedef struct {
    SifCmdHeader header;
    int recId;
    void *pktAddr;
    int rpcId;
    sceSifRpcClientData *client;
    unsigned int cid;
    unsigned int server;
    unsigned int buff;
    unsigned int cbuff;
} SifRpcRendPkt;

extern SifRpcData D_01B75B00;

void *_sceRpcGetFPacket(SifRpcData *rd);
void *_sceRpcGetFPacket2(SifRpcData *rd, int rid);

void sceSifExecRequest(sceSifServeData *sd) {
    int size = 0;
    int i;
    void *rec;
    SifRpcRendPkt *pkt;
    sceSifDmaData dmat[2];
    int j;
    int r;

    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec != 0) {
        size = sd->rsize;
    }

    if (sd->size > 0) {
        sceSifWriteBackDCache(sd->buff, sd->size);
    }

    if (size > 0) {
        sceSifWriteBackDCache(rec, size);
    }

    DI();
    if (sd->rid & 4) {
        pkt = _sceRpcGetFPacket2(&D_01B75B00, sd->rid >> 16);
    } else {
        pkt = _sceRpcGetFPacket(&D_01B75B00);
    }

    EI();
    pkt->cid = 0x8000000A;
    pkt->client = sd->client;
    if (sd->rmode != 0) {
        while (sceSifSendCmd(0x80000008, pkt, 0x40, rec, sd->receive, size) == 0) {
            ;
        }

        return;
    }

    pkt->rpcId = 0;
    i = 0;
    pkt->recId = 0;
    if (size > i) { /* i is still 0; the extra use of i gives it its register */
        dmat[0].src = (unsigned int)rec;
        dmat[0].dest = (unsigned int)sd->receive;
        dmat[0].size = size;
        dmat[0].u.attr = 0;
        i = 1;
    }

    dmat[i].src = (unsigned int)pkt;
    dmat[i].dest = (unsigned int)sd->paddr;
    dmat[i].size = 0x40;
    dmat[i].u.attr = 0;
    i++;
    do {
        r = sceSifSetDma(dmat, i);
        if (r != 0) {
            break;
        }

        for (j = 0x100000; j != -1; j--) {
        }
    } while (r == 0);
}
