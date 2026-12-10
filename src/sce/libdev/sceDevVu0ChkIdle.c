#include <libdev_internal.h>

// libdev: 1 while VU0 or VU1 is running.
int sceDevVu0ChkIdle(void) {
    unsigned int status;

    LIBDEV_CFC2(status, vi29);
    if ((status & VU_STAT_VU0_MASK) == VU_STAT_VU0_RUNNING) {
        return 1;
    }

    if ((status & VU_STAT_VU1_MASK) == VU_STAT_VU1_RUNNING) {
        return 1;
    }

    return 0;
}
