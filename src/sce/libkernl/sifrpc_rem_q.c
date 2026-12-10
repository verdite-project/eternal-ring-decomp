/* libkernl.a(sifrpc.o): sceSifRemoveRpcQueue (0x001D2728..0x001D27B0). */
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

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd) {
    sceSifQueueData *q;

    DI();
    q = D_01B75B00.active_queue;
    if (q == qd) {
        D_01B75B00.active_queue = q->next;
    } else {
        while (q != 0) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }

            q = q->next;
        }
    }

    EI();

    return q;
}
