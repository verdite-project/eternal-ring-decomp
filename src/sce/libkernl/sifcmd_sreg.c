#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/sifcmd.h"
#include <libkernl_internal.h>

extern int sceSifCmdSreg[];

void _set_sreg(void *pkt, void *data) {
    SifCmdSRegData *sr = pkt;
    SifCmdData *cd = data;

    cd->sreg[sr->rno] = sr->value;
}

void _change_addr(void *pkt, void *data) {
    SifCmdChangeAddrData *ca = pkt;
    SifCmdData *cd = data;

    cd->iopbuf = ca->newaddr;
}

int sceSifGetSreg(int reg) {
    return sceSifCmdSreg[reg];
}

int sceSifSetSreg(int reg, int val) {
    sceSifCmdSreg[reg] = val;

    return val;
}

void *sceSifGetDataTable(void) {
    return &sceSifCmdData;
}
