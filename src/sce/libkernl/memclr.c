/* libkernl.a(klib): memclr (0x001D46E0..0x001D4718). */

void memclr(void *p, int len)
{
    char *cp = p;

    while (len-- != 0) {
        *cp++ = 0;
    }
}
