/* libkernl.a(filestub.o): fs_read_intr (0x001D2EA0..0x001D2F30). */

void fs_read_intr(void *arg) {
    int *p;
    int i;
    char *dst;

    p = (int *)((int)arg | 0x20000000);
    if (p[0] > 0) {
        dst = (char *)p[2];
        for (i = 0; i < p[0]; i++) {
            char *src = (char *)p + 0x10;

            dst[i] = src[i];
        }
    }

    if (p[1] > 0) {
        dst = (char *)p[3];
        for (i = 0; i < p[1]; i++) {
            char *src = (char *)p + 0x50;

            dst[i] = src[i];
        }
    }
}
