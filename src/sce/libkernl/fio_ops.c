/* libkernl.a(fio.o): get_iob (0x001D2A90..0x001D2AB4). */
#include <libkernl_internal.h>

struct iob {
    int fd;
    unsigned int flag;
    int pad[2];
};

extern struct iob D_01B76050[16];

void *get_iob(unsigned int i) {
    if (i >= 16) {
        return 0;
    }

    return &D_01B76050[i];
}
