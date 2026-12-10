/* libcdvd.a(cdvd000): sceCdInitEeCB (0x001D8220). */
#include "sdk/eekernel.h"

extern int sceCdCbThreadId;
extern int sceCdAppThreadId;
extern struct ThreadParam sceCdCbThreadParam;
extern struct ThreadParam sceCdAppThreadStat;

extern void _Cdvd_cbLoop(void *arg);

extern char _gp[];

int sceCdInitEeCB(int priority, void *stack, int stackSize) {
    int r = 1;

    if (sceCdCbThreadId == 0) {
        sceCdAppThreadId = GetThreadId();
        ReferThreadStatus(sceCdAppThreadId, &sceCdAppThreadStat);
        sceCdCbThreadParam.stackSize = stackSize;
        sceCdCbThreadParam.gpReg = _gp;
        sceCdCbThreadParam.entry = _Cdvd_cbLoop;
        sceCdCbThreadParam.stack = stack;
        sceCdCbThreadParam.initPriority = priority;
        sceCdCbThreadId = CreateThread(&sceCdCbThreadParam);
        StartThread(sceCdCbThreadId, 0);
    } else {
        ChangeThreadPriority(sceCdCbThreadId, priority);
        r = 0;
    }

    return r;
}
