/* libkernl.a(sifrpc.o): sceSifCallRpc. */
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

extern SifRpcData D_01B75B00;

void *_sceRpcGetPacket(SifRpcData *rd);

int sceSifCallRpc(sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode,
        void *sendbuf, int ssize, void *recvbuf, int rsize, sceSifEndFunc end_func,
        void *end_param) {
    /* the client and packet words are written as words, the client's in this order;
       through the records, strict aliasing lets the scheduler interleave them */
    volatile int *vc = (volatile int *)cd;
    int *pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&D_01B75B00);
    if (pkt == 0) {
        return -1;
    }

    pid = pkt[6];
    vc[8] = (int)end_param;
    vc[0] = (int)pkt;
    vc[1] = pid;
    vc[7] = (int)end_func;
    pkt[8] = rpc_number;
    pkt[9] = ssize;
    pkt[10] = (int)recvbuf;
    pkt[11] = rsize;
    pkt[5] = (int)pkt;
    pkt[13] = cd->serve;
    pkt[7] = (int)cd;
    if ((mode & 2) == 0) {
        if (ssize > 0) {
            sceSifWriteBackDCache(sendbuf, ssize);
        }

        if (rsize > 0 && sendbuf != recvbuf) {
            sceSifWriteBackDCache(recvbuf, rsize);
        }
    }

    if (mode & 1) {
        if (end_func == 0) {
            pkt[12] = 0;
        } else {
            pkt[12] = 1;
        }

        cd->sema = -1;
        if (sceSifSendCmd(0x8000000A, pkt, 0x40, sendbuf, (void *)cd->buff, ssize) == 0) {
            return -2;
        }
    } else {
        buf.maxCount = 1;
        buf.initCount = 0;
        cd->sema = CreateSema(&buf);
        if (cd->sema < 0) {
            return -3;
        }

        pkt[12] = 1;
        if (sceSifSendCmd(0x8000000A, pkt, 0x40, sendbuf, (void *)cd->buff, ssize) == 0) {
            return -2;
        }

        WaitSema(cd->sema);
        DeleteSema(cd->sema);
    }

    return 0;
}
