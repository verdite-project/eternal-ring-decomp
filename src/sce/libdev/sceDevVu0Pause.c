/* libdev.a: sceDevVu0Pause */
#include <libdev_internal.h>

int sceDevVu0Pause(void) {
    unsigned int s;
    int ret = 0;

    switch (sceDevVu0GetStat()) {
    case 0:
    case 3:
        ret = 1;
        break;
    case 1:
    case 2:
        break;
    case 4:
        LIBDEV_CFC2(s, vi28);
        s |= 0x1;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }

    return ret;
}
