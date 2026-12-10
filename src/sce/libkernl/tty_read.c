/* libkernl.a(tty.o): sceTtyRead (0x001D1000..0x001D10D8). */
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

extern void QueuePeekReadDone(TtyQueue *q);

int sceTtyRead(void *buf, int size) {
    int i;
    char *p;

    for (i = 0; i < size; i++) {
        p = (char *)buf + i;
        while (((volatile TtyQueue *)sceTtyRec.q)->count == 0) {
        }

        *p = *sceTtyRec.q->rp;
        QueuePeekReadDone(sceTtyRec.q);
        if (*p == '\n' || *p == '\r') {
            return i + 1;
        }
    }

    return i;
}
