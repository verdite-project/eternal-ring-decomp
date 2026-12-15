/* SIF command packets and handlers shared by the kernel and RPC libraries. */
#ifndef SDK_SIFCMD_H
#define SDK_SIFCMD_H

#include "sdk/sifrpc.h"

/* psize counts the command packet bytes, dsize the separate DMA payload.
   The destination is an IOP bus address, as in sceSifDmaData. */
typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    unsigned int dest;
    unsigned int cid;
    unsigned int opt;
} SifCmdHeader;

typedef struct {
    SifCmdHeader header;
    int arglen;
    int mode;
    char arg[80];
} SifCmdResetData;

typedef struct {
    SifCmdHeader header;
    int newaddr;
} SifCmdChangeAddrData;

typedef struct {
    SifCmdHeader header;
    int rno;
    int value;
} SifCmdSRegData;

typedef struct {
    void (*fn)();
    void *data;
} SifCmdEntry;

typedef struct {
    int sendbuf;
    int ackbuf;
    int iopbuf;
    SifCmdEntry *systbl;
    int nsys;
    SifCmdEntry *usrtbl;
    int nusr;
    int *sreg;
} SifCmdData;

extern SifCmdData sceSifCmdData;

void sceSifRemoveCmdHandler(int cid); /* definition in sce/ */
unsigned int isceSifSendCmd(
        int cid, void *pkt, int pktsize, void *src, void *dest, int size); /* definition in sce/ */
void sceSifAddCmdHandler(int cid, void (*fn)(), void *data); /* definition in sce/ */
int sceSifGetSreg(int reg); /* definition in sce/ */
void sceSifInitCmd(void); /* definition in sce/ */
unsigned int sceSifSendCmd(
        int cid, void *pkt, int pktsize, void *src, void *dest, int size); /* definition in sce/ */
void sceSifSetDChain(void); /* the spelling at 1 site */
int isceSifSetDma(struct sceSifDmaData *sdd, int len); /* the spelling at 1 site */
#endif /* SDK_SIFCMD_H */
