/* libkernl.a(sifrpc.o): sceSifRegisterRpc. */
#include "sdk/sifrpc.h"

#define DI()                                                                  \
    do {                                                                      \
        unsigned int _st;                                                     \
        do {                                                                  \
            __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(_st)); \
        } while (_st & 0x10000);                                              \
    } while (0)

#define EI() __asm__ __volatile__("ei" : : : "memory")

void sceSifRegisterRpc(sceSifServeData *sd, unsigned int sid, sceSifRpcFunc func, void *buff,
        sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd) {
    sceSifServeData *q;

    DI();
    sd->next = 0;
    sd->link = 0;
    sd->command = sid;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (qd->link == 0) {
        qd->link = sd;
    } else {
        for (q = qd->link; q->link != 0; q = q->link) {
        }

        q->link = sd;
    }

    EI();
}
