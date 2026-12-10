/* libkernl.a(sifrpc.o): _request_end. */
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

/* the IOP's answer to a bind, call or rdata request */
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

void _sceRpcFreePacket(void *pkt);

void _request_end(void *pkt, void *data) {
    SifRpcRendPkt *rend = pkt;
    sceSifRpcClientData *cd;
    sceSifRpcClientData *answered;

    switch (rend->cid) {
    case 0x8000000A:
        answered = rend->client;
        if (answered->endFunc != 0) {
            answered->endFunc(answered->endParam);
        }

        break;
    case 0x80000009:
        answered = rend->client;
        answered->serve = rend->server;
        answered->buff = rend->buff;
        answered->cbuff = rend->cbuff;
        break;
    case 0x8000000C: /* nothing to finish for an rdata reply; the case shapes the switch */
        break;
    }

    cd = rend->client;
    if (cd->sema >= 0) {
        iSignalSema(cd->sema);
    }

    _sceRpcFreePacket(cd->pkt);
    cd->pkt = 0;
}
