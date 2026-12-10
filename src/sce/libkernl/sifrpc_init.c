/* libkernl.a(sifrpc.o): sceSifInitRpc. */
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

extern int sceSifRpcInited;
extern SifRpcPkt D_01B74300[32]; /* the request packets */
extern int D_01B74B00[512]; /* the rdata packets */
extern int D_01B75300[512]; /* the client packets */
extern SifRpcData D_01B75B00;

void sceSifInitRpc(int mode) {
    SifCmdHeader *hdr;

    if (sceSifRpcInited != 0) {
        return;
    }

    sceSifRpcInited = 1;
    sceSifInitCmd();
    DI();
    D_01B75B00.pkt_table = (void *)((unsigned int)D_01B74300 | 0x20000000);
    D_01B75B00.pkt_table_len = 32;
    D_01B75B00.unused1 = 0;
    D_01B75B00.unused2 = 0;
    D_01B75B00.rdata_table = (unsigned char *)((unsigned int)D_01B74B00 | 0x20000000);
    D_01B75B00.rdata_table_len = 32;
    D_01B75B00.client_table = (unsigned char *)((unsigned int)D_01B75300 | 0x20000000);
    D_01B75B00.client_table_len = 32;
    D_01B75B00.rdata_table_idx = 0;
    D_01B75B00.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &D_01B75B00);
    sceSifAddCmdHandler(0x80000009, _request_bind, &D_01B75B00);
    sceSifAddCmdHandler(0x8000000A, _request_call, &D_01B75B00);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &D_01B75B00);
    EI();
    if (sceSifGetReg(0x80000002) != 0) {
        return;
    }

    hdr = &D_01B74300[1].rpch.header;
    hdr->opt = 1;
    sceSifSendCmd(0x80000002, hdr, 0x10, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {
    }

    sceSifSetReg(0x80000002, 1);
}
