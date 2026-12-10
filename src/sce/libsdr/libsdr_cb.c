/* libsdr.a: sceSdRemoteCallbackInit.._sdrCB (0x001E2AE0..0x001E2D00). */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"

void sceSifRegisterRpc(sceSifServeData *sd, unsigned int sid, sceSifRpcFunc func, void *buff,
        sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *queue);
void sceSifSetRpcQueue(sceSifQueueData *qd, int key);
void sceSifRpcLoop(sceSifQueueData *qd);
int sceSdRemote(int mode, ...);

static const char sceSdrCant[48] = "Can't start thread for streaming.\n";

extern int sceSdrCbA, sceSdrCbB, sceSdrCbC, sceSdrCbD, sceSdrCbE, sceSdrCbF, sceSdrCbG, sceSdrCbH,
        sceSdrCbI;
extern char sceSdrStack[0x1100];
extern char sceSdrRecv[0x40];
extern char _gp[];

void _sdrCBThread(void *arg);
void *_sdrCB(int fno, void *buff, int size);

int sceSdRemoteCallbackInit(int priority) {
    struct ThreadParam tp;

    sceSdrCbA = 0;
    sceSdrCbB = 0;
    sceSdrCbC = 0;
    sceSdrCbD = 0;
    sceSdrCbE = 0;
    sceSdrCbF = 0;
    sceSdrCbG = 0;
    sceSdrCbH = 0;
    sceSdrCbI = 0;
    sceSdRemote(1, 0xE620);
    tp.entry = _sdrCBThread;
    tp.stack = sceSdrStack;
    tp.stackSize = 0x1000;
    tp.initPriority = priority;
    tp.gpReg = _gp;
    tp.option = CreateThread(&tp);
    if (StartThread(tp.option, 0) < 0) {
        printf(sceSdrCant);

        return -1;
    }

    return tp.option;
}

void _sdrCBThread(void *arg) {
    sceSifQueueData qd;
    char sd[0x50]; /* derived name: the serve record, in a 0x50-byte slot */

    sceSifInitRpc(0);
    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifRegisterRpc((sceSifServeData *)sd, 0x80000704, _sdrCB, sceSdrRecv, 0, 0, &qd);
    sceSifRpcLoop(&qd);
}

/* the RPC server the streaming thread runs: the command in the request
   buffer's first word picks a callback slot to run */
void *_sdrCB(int fno, void *buff, int size) {
    switch (*(int *)buff) {
    case 1:
        if (sceSdrCbA) {
            ((void (*)(void))sceSdrCbA)();
        }

        break;
    case 2:
        if (sceSdrCbB) {
            ((void (*)(void))sceSdrCbB)();
        }

        break;
    case 3:
        if (sceSdrCbC) {
            ((void (*)(void))sceSdrCbC)();
        }

        break;
    case 11:
        if (sceSdrCbD) {
            ((void (*)(int, int))sceSdrCbD)(0, sceSdrCbG);
        }

        break;
    case 12:
        if (sceSdrCbE) {
            ((void (*)(int, int))sceSdrCbE)(1, sceSdrCbH);
        }

        break;
    case 13:
        if (sceSdrCbF) {
            ((void (*)(int, int))sceSdrCbF)(((int *)buff)[1], sceSdrCbI);
        }

        break;
    }

    return 0;
}
