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

void _request_rdata(void *pkt, void *data) {
    int *req = pkt;
    int *rend = _sceRpcGetFPacket(data);
    int paddr = req[5], client = req[7];

    rend[5] = paddr;
    rend[7] = client;
    rend[8] = 0x8000000C;
    isceSifSendCmd(0x80000008, rend, 0x40, (void *)req[8], (void *)req[9], req[10]);
}
