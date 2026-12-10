/* libdev.a: sceDevVu0Reset */
#include <libdev_internal.h>

void sceDevVu0Reset(void) {
    unsigned int s;

    LIBDEV_CFC2(s, vi28);
    s |= 0x2;
    LIBDEV_CTC2(s, vi28);
}
