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

void *_search_svdata(unsigned int sid, SifRpcData *rd) {
    sceSifQueueData *q;
    sceSifServeData *s;

    for (q = rd->active_queue; q != 0; q = q->next) {
        for (s = q->link; s != 0; s = s->link) {
            if (s->command == sid) {
                return s;
            }
        }
    }

    return 0;
}

void _request_bind(void *pkt, void *data) {
    int *req = pkt;
    int *rend = _sceRpcGetFPacket(data);
    int paddr = req[5], client = req[7];
    int *sv;

    rend[7] = client;
    rend[5] = paddr;
    rend[8] = 0x80000009;
    sv = _search_svdata(req[8], data);
    if (sv == 0) {
        rend[9] = 0;
        rend[10] = 0;
        rend[11] = 0;
    } else {
        rend[9] = (int)sv;
        rend[10] = sv[2];
        rend[11] = sv[5];
    }

    isceSifSendCmd(0x80000008, rend, 0x40, 0, 0, 0);
}
