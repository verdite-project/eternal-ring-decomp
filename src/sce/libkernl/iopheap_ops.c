/* libkernl.a(iopheap.o): sceSifAllocIopHeap and sceSifFreeIopHeap. */
#include "sdk/sifrpc.h"

extern int sceHeapBind;
extern sceSifRpcClientData sceHeapClient;
extern int sceHeapRecv;
extern int sceHeapAllocArg;
extern int sceHeapFreeArg;

int sceSifAllocIopHeap(int size) {
    int ret = sceHeapBind;

    if (ret < 0) {
        return 0;
    }

    sceHeapAllocArg = size;
    ret = sceSifCallRpc(&sceHeapClient, 1, 0, &sceHeapAllocArg, 4, &sceHeapRecv, 4, 0, 0);
    if (ret >= 0) {
        return sceHeapRecv;
    }

    return 0;
}

int sceSifFreeIopHeap(int addr) {
    int v2 = sceHeapBind;

    if (v2 < 0) {
        return 0;
    }

    sceHeapFreeArg = addr;
    v2 = sceSifCallRpc(&sceHeapClient, 2, 0, &sceHeapFreeArg, 4, &sceHeapRecv, 4, 0, 0);
    if (v2 < 0) {
        return -1;
    }

    return sceHeapRecv;
}
