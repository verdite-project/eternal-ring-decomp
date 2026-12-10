#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include <libkernl_internal.h>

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
extern int sceSifCmdDmacId;

void sceSifExitCmd(void) {
    DisableDmac(5);
    RemoveDmacHandler(5, sceSifCmdDmacId);
}

SifCmdEntry *sceSifSetCmdBuffer(SifCmdEntry *tbl, int n) {
    SifCmdEntry *old = sceSifCmdData.usrtbl;

    sceSifCmdData.usrtbl = tbl;
    sceSifCmdData.nusr = n;

    return old;
}

SifCmdEntry *sceSifSetSysCmdBuffer(SifCmdEntry *tbl, int n) {
    SifCmdEntry *old = sceSifCmdData.systbl;

    sceSifCmdData.systbl = tbl;
    sceSifCmdData.nsys = n;

    return old;
}

void sceSifAddCmdHandler(int cid, void (*fn)(), void *data) {
    int off = cid * 8;
    SifCmdEntry *h;

    if (cid >= 0) {
        goto pos;
    }

    cid = (int)sceSifCmdData.systbl;
    goto done;
pos:
    cid = (int)sceSifCmdData.usrtbl;
done:
    off += cid;
    h = (SifCmdEntry *)off;
    h->fn = fn;
    h->data = data;
}

void sceSifRemoveCmdHandler(int cid) {
    int off = cid * 8;

    if (cid < 0) {
        cid = (int)sceSifCmdData.systbl;
    } else {
        cid = (int)sceSifCmdData.usrtbl;
    }

    off += cid;
    ((SifCmdEntry *)off)->fn = 0;
}
