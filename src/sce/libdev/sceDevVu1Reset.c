/* libdev.a: sceDevVu1Reset */
#include <libdev_internal.h>

void sceDevVu1Reset(void) {
    unsigned int s;

    LIBDEV_CFC2(s, vi28);
    s |= 0x200;
    LIBDEV_CTC2(s, vi28);
}
