/* libkernl.a(tty.o): ring queue helpers (0x001D0C88..0x001D0D30). */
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

extern TtyQueue sceTtyQueue;

void *QueueInit(int size) {
    sceTtyQueue.size = size;
    sceTtyQueue.count = 0;
    sceTtyQueue.wp = sceTtyQueue.buf;
    sceTtyQueue.rp = sceTtyQueue.buf;

    return &sceTtyQueue;
}

void QueuePeekWriteDone(TtyQueue *q) {
    int count = q->count + 1;
    char *wp = q->wp + 1;
    int cap = q->size;

    q->count = count;
    cap += 0x10;
    {
        char *end = (char *)q + cap;

        q->wp = wp;
        if (wp == end) {
            q->wp = q->buf;
        }
    }
}

void QueuePeekReadDone(TtyQueue *q) {
    q->count--;
    q->rp++;
    if (q->rp == (char *)q + (q->size + 0x10)) {
        q->rp = q->buf;
    }
}
