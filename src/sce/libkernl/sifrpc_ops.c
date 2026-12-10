/* libkernl.a(sifrpc.o): _sceRpcGetPacket (0x001D1D78..0x001D1E20). */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

#define DI()                                  \
    __asm__ __volatile__("lui $3, 0x1\n\t"    \
                         "nop\n"              \
                         "1:\n\t"             \
                         "di\n\t"             \
                         "sync.p\n\t"         \
                         "mfc0 $2, $12\n\t"   \
                         "and $2, $2, $3\n\t" \
                         "nop\n\t"            \
                         "bnez $2, 1b\n\t"    \
            :                                 \
            :                                 \
            : "$2", "$3", "memory")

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

void *_sceRpcGetPacket(SifRpcData *rd) {
    SifRpcPkt *p;
    int i;
    int sid;

    DI();
    p = rd->pkt_table;
    for (i = 0; i < rd->pkt_table_len; i++) {
        if ((p->rpch.recId & 1) == 0) {
            p->rpch.recId = (i << 16) | 5;
            ++rd->pid;
            if (rd->pid == 1) {
                ++rd->pid;
                sid = 1;
            } else {
                sid = rd->pid;
            }

            p->rpch.rpcId = sid;
            p->rpch.pktAddr = p;
            EI();

            return p;
        }

        p++;
    }

    EI();

    return 0;
}
