/* libkernl.a(sifrpc.o): sceSifSetRpcQueue (0x001D25A0..0x001D2618). */
#include "sdk/sifrpc.h"

#define DI()                                                                  \
    do {                                                                      \
        unsigned int _st;                                                     \
        do {                                                                  \
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(_st)); \
        } while (_st & 0x10000);                                              \
    } while (0)

#define EI() __asm__ __volatile__("ei")

typedef struct {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    unsigned char *rdata_table;
    int rdata_table_len;
    unsigned char *client_table;
    int client_table_len;
    int rdata_table_idx;
    sceSifQueueData *active_queue;
} SifRpcData;

extern SifRpcData D_01B75B00;

void sceSifSetRpcQueue(sceSifQueueData *qd, int key) {
    sceSifQueueData *q;

    DI();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    q = D_01B75B00.active_queue;
    if (q == 0) {
        D_01B75B00.active_queue = qd;
    } else {
        while (q->next != 0) {
            q = q->next;
        }

        q->next = qd;
    }

    EI();
}
