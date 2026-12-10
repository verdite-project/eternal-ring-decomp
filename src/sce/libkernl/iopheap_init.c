/* libkernl.a(iopheap.o): sceSifInitIopHeap (0x001D3278..0x001D3308). */
#include "sdk/sifrpc.h"

extern int sceHeapBind;
extern sceSifRpcClientData sceHeapClient;

int sceSifInitIopHeap(void) {
    int i;
    int ret;
    int val;

    for (;;) {
        ret = sceSifBindRpc(&sceHeapClient, 0x80000003, 0);
        if (ret < 0) {
            return -1;
        }

        val = sceHeapClient.serve;
        if (val != 0) {
            sceHeapBind = 0;
            break;
        }

        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }

    return 0;
}
