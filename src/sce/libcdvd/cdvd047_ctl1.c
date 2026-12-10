#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int sceCdStStarted;
extern sceCdRMode sceCdStMode;

int sceCdStInit(int bufmax, int bankmax, void *buf) {
    sceCdStStarted = 0;

    return sceCdStream(bufmax, bankmax, buf, 5, &sceCdStMode);
}

int sceCdStStart(int lsn, sceCdRMode *mode) {
    sceCdStStarted = 1;

    return sceCdStream(lsn, 0, 0, 1, mode);
}

int sceCdStSeek(int lsn) {
    return sceCdStream(lsn, 0, 0, 4, &sceCdStMode);
}

int sceCdStStop(void) {
    sceCdStStarted = 0;

    return sceCdStream(0, 0, 0, 3, &sceCdStMode);
}
