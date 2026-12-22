/* Comparison only. The two interrupt control sequences are absent.
   See sceSifInitCmd.md before using the draft. */
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/sifrpc.h"
#include "sdk/sifcmd.h"
#include <libkernl_internal.h>

extern int sceSifCmdDmacId;
extern unsigned char D_01B76680[];
extern unsigned char D_01B76700[];
extern SifCmdChangeAddrData D_01B76740;
extern SifCmdEntry D_01B76780[32];
extern int sceSifCmdSreg[32];

void sceSifInitCmd(void) {
    SifCmdEntry *entry;
    int i;

    /* Missing interrupt disable and status loop. */
    sceSifCmdData.sendbuf = (unsigned int)D_01B76680 | EE_UNCACHED_ALIAS;
    sceSifCmdData.ackbuf = (unsigned int)D_01B76700 | EE_UNCACHED_ALIAS;
    sceSifCmdData.iopbuf = 0;
    sceSifCmdData.systbl = D_01B76780;
    sceSifCmdData.nsys = 32;
    sceSifCmdData.usrtbl = 0;
    sceSifCmdData.nusr = 0;
    sceSifCmdData.sreg = sceSifCmdSreg;
    entry = D_01B76780;
    for (i = 31; i >= 0; i--) {
        entry->fn = 0;
        entry->data = 0;
        entry++;
    }

    for (i = 31; i >= 0; i--) {
        sceSifCmdSreg[i] = 0;
    }

    D_01B76780[0].fn = _change_addr;
    D_01B76780[0].data = &sceSifCmdData;
    D_01B76780[1].fn = _set_sreg;
    D_01B76780[1].data = &sceSifCmdData;
    /* Missing interrupt enable. */
    FlushCache(0);
    if (*D_STAT & 0x20) {
        *D_STAT = 0x20;
    }

    if (!(*D5_CHCR & D_CHCR_STR)) {
        sceSifSetDChain();
    }

    sceSifCmdDmacId = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    sceSifCmdData.iopbuf = sceSifGetReg(0x80000000);
    if (sceSifCmdData.iopbuf != 0) {
        D_01B76740.newaddr = (int)D_01B76680;
        sceSifSendCmd(0x80000000, &D_01B76740, sizeof(D_01B76740), 0, 0, 0);

        return;
    }

    while ((sceSifGetReg(4) & 0x20000) == 0) {
    }

    sceSifCmdData.iopbuf = sceSifGetReg(2);
    sceSifSetReg(0x80000000, sceSifCmdData.iopbuf);
    sceSifSetReg(0x80000001, (int)&sceSifCmdData);
    D_01B76740.newaddr = (int)D_01B76680;
    D_01B76740.header.opt = 0;
    sceSifSendCmd(0x80000002, &D_01B76740, sizeof(D_01B76740), 0, 0, 0);
}
