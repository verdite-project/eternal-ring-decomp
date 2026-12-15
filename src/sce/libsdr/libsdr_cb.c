/* Streaming audio callback server. */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"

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
    tp.gpReg = &_gp;
    tp.option = CreateThread(&tp);
    if (StartThread(tp.option, 0) < 0) {
        printf("Can't start thread for streaming.\n");

        return -1;
    }

    return tp.option;
}

void _sdrCBThread(void *arg) {
    sceSifQueueData qd;
    sceSifServeData sd;

    (void)arg;
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifRegisterRpc(&sd, 0x80000704, _sdrCB, sceSdrRecv, 0, 0, &qd);
    sceSifRpcLoop(&qd);
}

void *_sdrCB(int fno, void *buff, int size) {
    int *request = buff;

    (void)fno;
    (void)size;
    switch (request[0]) {
    case 1:
        if (sceSdrCbA) {
            sceSdrCbA();
        }

        break;
    case 2:
        if (sceSdrCbB) {
            sceSdrCbB();
        }

        break;
    case 3:
        if (sceSdrCbC) {
            sceSdrCbC();
        }

        break;
    case 11:
        if (sceSdrCbD) {
            sceSdrCbD(0, sceSdrCbG);
        }

        break;
    case 12:
        if (sceSdrCbE) {
            sceSdrCbE(1, sceSdrCbH);
        }

        break;
    case 13:
        if (sceSdrCbF) {
            sceSdrCbF(request[1], sceSdrCbI);
        }

        break;
    }

    return 0;
}
