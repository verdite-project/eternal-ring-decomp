/* libkernl.a(tty.o): sceTtyWrite. */
#include "sdk/eekernel.h"
#include <libkernl_internal.h>

typedef struct {
    int size;
    int count;
    char *rp;
    char *wp;
    char buf[256];
} TtyQueue;

typedef struct {
    volatile int s;
    volatile int wlen;
    volatile int rlen;
    volatile int busy;
    char *wbuf;
    char *rbuf;
    TtyQueue *q;
} TtyRec;

extern TtyRec sceTtyRec;

#define DI()                                                                  \
    do {                                                                      \
        unsigned int _st;                                                     \
        do {                                                                  \
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(_st)); \
        } while (_st & 0x10000);                                              \
    } while (0)

#define EI() __asm__ __volatile__("ei" : : : "memory")

extern char sceTtySbuf[];

int sceTtyWrite(const char *buf, int len) {
    char *hdr;
    char *out;
    int i = 0;
    int n = 0;

    if (sceTtyRec.busy != 0) {
        return -1;
    }

    DI();
    sceTtyRec.busy = 1;
    /* the send buffer is addressed through the uncached accelerated window */
    sceTtyRec.wbuf = (char *)((unsigned int)sceTtySbuf | 0x20000000);
    hdr = sceTtyRec.wbuf;
    out = hdr + 12;
    while (len-- != 0) {
        if (*buf == '\n') {
            *out = '\r';
            n++;
            out++;
            if (n >= 256) {
                break;
            }
        }

        *out = *buf;
        n++;
        buf++;
        out++;
        i++;
        if (n >= 256) {
            break;
        }
    }

    sceTtyRec.wlen = n + 12;
    *(short *)hdr = sceTtyRec.wlen;
    if (sceDeci2ReqSend(sceTtyRec.s, hdr[7]) < 0) {
        sceTtyRec.busy = 0;
        EI();

        return -1;
    }

    while (sceTtyRec.busy != 0) {
        sceDeci2Poll(sceTtyRec.s);
    }

    EI();

    return i;
}
