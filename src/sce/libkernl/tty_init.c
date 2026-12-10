/* libkernl.a(tty.o): sceTtyInit (0x001D10D8..0x001D1198). */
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
extern char sceTtySbuf[];
extern char sceTtyRbuf[];

extern void sceTtyHandler(int event, int param, void *opt);
extern void *QueueInit(int size);

int sceTtyInit(void) {
    char *snd;
    char *rcv;

    FlushCache(0);
    sceTtyRec.s = sceDeci2Open(0x210, &sceTtyRec, sceTtyHandler);
    if (sceTtyRec.s < 0) {
        return 0;
    }

    sceTtyRec.busy = 0;
    rcv = (char *)((unsigned int)sceTtyRbuf | 0x20000000);
    snd = (char *)((unsigned int)sceTtySbuf | 0x20000000);
    sceTtyRec.wlen = 0;
    sceTtyRec.rlen = 0;
    sceTtyRec.rbuf = rcv;
    sceTtyRec.wbuf = snd;
    *(short *)(snd + 4) = 0x210;
    snd[6] = 'E';
    snd[7] = 'H';
    *(short *)(snd + 2) = 0;
    *(int *)(snd + 8) = 0;
    sceTtyRec.q = QueueInit(256);

    return 1;
}
