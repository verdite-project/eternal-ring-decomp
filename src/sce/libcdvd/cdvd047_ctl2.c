#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int sceCdStStarted;
extern sceCdRMode sceCdStMode;

int sceCdStPause(void) {
    sceCdStStarted = 0;
    if (SCE_CD_debug > 0) {
        printf("sceCdStPause call\n");
    }

    return sceCdStream(0, 0, 0, 7, &sceCdStMode);
}

int sceCdStResume(void) {
    sceCdStStarted = 1;
    if (SCE_CD_debug > 0) {
        printf("sceCdStResume call\n");
    }

    return sceCdStream(0, 0, 0, 8, &sceCdStMode);
}

int sceCdStStat(void) {
    if (SCE_CD_debug > 0) {
        printf("sceCdStStat call\n");
    }

    return sceCdStream(0, 0, 0, 6, &sceCdStMode);
}
