/* libkernl.a(iopheap.o): sceSifLoadIopHeap (0x001D33F0..0x001D34D0). */
#include "sdk/sifrpc.h"

typedef struct {
    int addr;
    char name[252];
} SifHeapReq;

extern int sceHeapBind;
extern sceSifRpcClientData sceHeapClient;
extern int sceHeapRecv;
extern SifHeapReq sceHeapLoadReq;

int sceSifLoadIopHeap(char *name, void *addr) {
    int i;

    if (sceHeapBind < 0) {
        return 0;
    }

    for (i = 0; i < 252; i++) {
        sceHeapLoadReq.name[i] = name[i];
        if (sceHeapLoadReq.name[i] == 0) {
            break;
        }
    }

    if (i == 252) {
        sceHeapLoadReq.name[251] = 0;
        i = 251;
    }

    sceHeapLoadReq.addr = (int)addr;
    sceHeapLoadReq.name[251] = 0;
    if (sceSifCallRpc(&sceHeapClient, 3, 0, &sceHeapLoadReq, i + 5, &sceHeapRecv, 4, 0, 0) >= 0) {
        return sceHeapRecv;
    }

    return -1;
}
