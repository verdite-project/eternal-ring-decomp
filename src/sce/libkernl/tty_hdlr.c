/* libkernl.a(tty.o): sceTtyHandler (0x001D0D30..0x001D0EB0). */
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

extern void QueuePeekWriteDone(TtyQueue *q);

void sceTtyHandler(int event, int param, void *opt) {
    TtyRec *tty = opt;
    int n;
    int i;
    char *hdr;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if (320 < (unsigned int)(tty->rlen + param)) {
                kprintf("TTY: packet size larger than expect\n");
            }

            i = sceDeci2ExRecv(tty->s, tty->rbuf + tty->rlen, (unsigned short)param);
            if (i < 0) {
                kprintf("TTY: receive error");
            }

            tty->rlen = tty->rlen + i;

            return;
        }

        hdr = tty->rbuf;
        for (i = 12; i < *(unsigned short *)hdr; i++) {
            *tty->q->wp = tty->rbuf[i];
            QueuePeekWriteDone(tty->q);
        }

        tty->rlen = 0;

        return;
    case 3:
        n = sceDeci2ExSend(tty->s, tty->wbuf, (unsigned short)tty->wlen);
        if (n < 0) {
            kprintf("TTY: send err %d\n", n);
            break;
        }

        tty->wbuf = tty->wbuf + n;
        tty->wlen = tty->wlen - n;

        return;
    case 4:
        if (tty->wlen != 0) {
            kprintf("TTY: err ti->wlen=%08x\n", tty->wlen);
        }

        break;
    default:
        return;
    }

    tty->busy = 0;
}
