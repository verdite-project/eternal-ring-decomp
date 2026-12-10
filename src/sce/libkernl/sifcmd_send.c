/* libkernl.a(sifcmd.o): sceSifSendCmd and isceSifSendCmd. */
#include <libkernl_internal.h>

extern int _sceSifSendCmd(
        int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);

unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size) {
    return _sceSifSendCmd(cid, 0, pkt, pktsize, src, dest, size);
}

unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size) {
    return _sceSifSendCmd(cid, 1, pkt, pktsize, src, dest, size);
}
