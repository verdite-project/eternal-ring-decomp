/* libkernl.a(intr.o): interrupt-context kernel wrappers (0x001D0BC8..0x001D0C88). */
#include "sdk/eekernel.h"
#include <libkernl_internal.h>

#define SYNC() __asm__ __volatile__("sync" : : : "memory")

int _iSetAlarm(unsigned short time, void (*handler)(int, unsigned short, void *), void *arg);
int _iReleaseAlarm(int id);

int iEnableIntc(int cause) {
    int r = _iEnableIntc(cause);

    SYNC();

    return r;
}

int iDisableIntc(int cause) {
    int r = _iDisableIntc(cause);

    SYNC();

    return r;
}

int iEnableDmac(int channel) {
    int r = _iEnableDmac(channel);

    SYNC();

    return r;
}

int iDisableDmac(int channel) {
    int r = _iDisableDmac(channel);

    SYNC();

    return r;
}

int iSetAlarm(unsigned short time, void (*handler)(int, unsigned short, void *), void *arg) {
    int r = _iSetAlarm(time, handler, arg);

    SYNC();

    return r;
}

int iReleaseAlarm(int id) {
    int r = _iReleaseAlarm(id);

    SYNC();

    return r;
}
